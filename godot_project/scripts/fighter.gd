class_name Fighter
extends CharacterBody3D
## Hemayet / Nannua — fighting character.
## States: idle, walk, jump, punch, kick, special, block, hit, stun, down, getup, dance, defeat

enum State { IDLE, WALK, JUMP, PUNCH, KICK, SPECIAL, BLOCK, HIT, STUN, DOWN, GETUP, DANCE, DEFEAT }

signal health_changed(current, maximum)
signal defeated(fighter)
signal said(fighter, text)

const MAX_HEALTH := 100.0
const WALK_SPEED := 4.5
const GRAVITY := 18.0
const JUMP_VELOCITY := 7.0
const ARENA_HALF := 16.0

# Combat tuning
const PUNCH_DAMAGE := 6.0
const KICK_DAMAGE := 10.0
const SPECIAL_DAMAGE := 18.0
const BLOCK_MULT := 0.2
const ATTACK_RANGE := 1.9
const ATTACK_ARC := deg_to_rad(70.0)

var fighter_name := "Hemayet"
var is_p1 := true
var health := MAX_HEALTH
var state: State = State.IDLE
var facing := 1.0 # +1 right, -1 left
var opponent: Fighter = null
var blocking := false
var invulnerable := false
var touch_move := Vector2.ZERO   # set by on-screen dpad
var touch_block := false         # set by on-screen block button

# timers
var state_timer := 0.0
var hit_active := false
var hit_done := false
var combo_count := 0
var combo_timer := 0.0

# meshes built in _ready
var body_mesh: MeshInstance3D
var head_mesh: MeshInstance3D
var arm_l: MeshInstance3D
var arm_r: MeshInstance3D
var leg_l: MeshInstance3D
var leg_r: MeshInstance3D
var mat_body: StandardMaterial3D
var mat_skin: StandardMaterial3D
var mat_cloth: StandardMaterial3D

# dialogue
const DIALOGUE := {
	"intro": ["এই নান্নুয়া, আয় মাঠে!", "এবার কিন্তু ছাড় নাই!", "দেখি কত শক্তি আছে!"],
	"nannua_intro": ["আগে ধরতে পারলে ধর!", "এত সহজে হারব না!", "আজ তোকে হারাব!"],
	"win": ["হেমায়েত বিজয়ী!", "নান্নুয়া বিজয়ী!"],
	"hit": ["উফ!", "আরে!", "বাহ!"],
}

func _ready() -> void:
	collision_layer = 2
	collision_mask = 1 | 2
	_build_visuals()
	say_intro()

func _build_visuals() -> void:
	# colors: Hemayet = green vest, Nannua = red vest
	var cloth_col := Color(0.15, 0.55, 0.2) if is_p1 else Color(0.75, 0.15, 0.15)
	var cloth_col2 := Color(0.9, 0.85, 0.7) if is_p1 else Color(0.2, 0.4, 0.8)

	mat_body = StandardMaterial3D.new()
	mat_body.albedo_color = Color(0.85, 0.65, 0.5) # skin
	mat_cloth = StandardMaterial3D.new()
	mat_cloth.albedo_color = cloth_col
	mat_skin = StandardMaterial3D.new()
	mat_skin.albedo_color = cloth_col2

	# body capsule
	var cap := CapsuleMesh.new()
	cap.radius = 0.35
	cap.height = 1.5
	body_mesh = MeshInstance3D.new()
	body_mesh.mesh = cap
	body_mesh.material_override = mat_cloth
	body_mesh.position.y = 1.0
	add_child(body_mesh)

	# head
	var sph := SphereMesh.new()
	sph.radius = 0.28
	sph.height = 0.56
	head_mesh = MeshInstance3D.new()
	head_mesh.mesh = sph
	head_mesh.material_override = mat_body
	head_mesh.position.y = 1.95
	add_child(head_mesh)

	# arms (punch visuals)
	arm_l = _limb(Vector3(-0.45, 1.35, 0), mat_body, Vector3(0.16, 0.7, 0.16))
	arm_r = _limb(Vector3(0.45, 1.35, 0), mat_body, Vector3(0.16, 0.7, 0.16))
	# legs
	leg_l = _limb(Vector3(-0.18, 0.45, 0), mat_skin, Vector3(0.2, 0.9, 0.2))
	leg_r = _limb(Vector3(0.18, 0.45, 0), mat_skin, Vector3(0.2, 0.9, 0.2))

	# collision capsule
	var col := CollisionShape3D.new()
	var shape := CapsuleShape3D.new()
	shape.radius = 0.4
	shape.height = 1.9
	col.shape = shape
	col.position.y = 0.95
	add_child(col)

func _limb(pos: Vector3, mat: Material, scale_v: Vector3) -> MeshInstance3D:
	var m := MeshInstance3D.new()
	var box := BoxMesh.new()
	box.size = scale_v
	m.mesh = box
	m.material_override = mat
	m.position = pos
	add_child(m)
	return m

func _physics_process(delta: float) -> void:
	state_timer += delta
	combo_timer -= delta
	if combo_timer <= 0.0:
		combo_count = 0

	match state:
		State.IDLE, State.WALK, State.BLOCK:
			_read_movement(delta)
		State.JUMP:
			_read_air(delta)
		State.PUNCH, State.KICK, State.SPECIAL:
			_attack_tick(delta)
		State.HIT:
			velocity.x = move_toward(velocity.x, 0, 8.0 * delta)
			_apply_gravity(delta)
		State.STUN:
			_apply_gravity(delta)
		State.DOWN:
			if state_timer > 1.1:
				state = State.GETUP
				state_timer = 0.0
			_apply_gravity(delta)
		State.GETUP:
			if state_timer > 0.45:
				_to_idle()
		State.DANCE:
			rotation.y += delta * 6.0
			_apply_gravity(delta)
		State.DEFEAT:
			rotation.x = move_toward(rotation.x, -PI / 2, delta * 4.0)
			_apply_gravity(delta)

	# keep inside arena
	global_position.x = clampf(global_position.x, -ARENA_HALF, ARENA_HALF)
	global_position.z = clampf(global_position.z, -ARENA_HALF * 0.6, ARENA_HALF * 0.6)

	move_and_slide()
	_update_facing()
	_animate(delta)

func _read_movement(delta: float) -> void:
	var mv := _move_input()
	blocking = state == State.BLOCK or (state != State.BLOCK and _block_held())
	if blocking and state != State.BLOCK:
		state = State.BLOCK
	elif not blocking and state == State.BLOCK:
		_to_idle()

	velocity.x = mv.x * WALK_SPEED
	velocity.z = mv.y * WALK_SPEED
	if is_on_floor():
		if mv.length() > 0.1:
			if state != State.BLOCK:
				state = State.WALK
		else:
			_to_idle()
	if _jump_pressed() and is_on_floor() and not blocking:
		velocity.y = JUMP_VELOCITY
		state = State.JUMP
		state_timer = 0.0
	_apply_gravity(delta)

func _read_air(delta: float) -> void:
	var mv := _move_input()
	velocity.x = mv.x * WALK_SPEED * 0.6
	velocity.z = mv.y * WALK_SPEED * 0.6
	_apply_gravity(delta)
	if is_on_floor() and velocity.y <= 0:
		_to_idle()

func _attack_tick(delta: float) -> void:
	# lunge forward slightly during attack
	velocity.x = move_toward(velocity.x, facing * 1.2, 6.0 * delta)
	velocity.z = 0.0
	_apply_gravity(delta)

	var dur := 0.55
	match state:
		State.KICK: dur = 0.7
		State.SPECIAL: dur = 0.9

	# hit becomes active mid-swing
	var active_start := 0.18
	if not hit_active and state_timer >= active_start:
		hit_active = true
	if hit_active and not hit_done:
		_try_hit()
	if state_timer >= dur:
		_to_idle()

func _try_hit() -> void:
	if not opponent or opponent.invulnerable or opponent.state == State.DEFEAT:
		return
	if opponent.state == State.DOWN or opponent.state == State.GETUP:
		return
	var to_opp := opponent.global_position - global_position
	to_opp.y = 0
	var dist := to_opp.length()
	if dist > ATTACK_RANGE + 0.4:
		return
	var dir := to_opp.normalized()
	var my_fwd := Vector3(facing, 0, 0)
	if dir.dot(my_fwd) < cos(ATTACK_ARC):
		return
	hit_done = true
	var dmg := PUNCH_DAMAGE
	match state:
		State.KICK: dmg = KICK_DAMAGE
		State.SPECIAL: dmg = SPECIAL_DAMAGE
	opponent.take_hit(dmg, self, state)

func take_hit(damage: float, attacker: Fighter, attack_state: int) -> void:
	if state == State.DEFEAT or invulnerable:
		return
	var final := damage
	var blocked := blocking or state == State.BLOCK
	if blocked:
		final *= BLOCK_MULT
	health = maxf(0.0, health - final)
	health_changed.emit(health, MAX_HEALTH)

	if health <= 0.0:
		state = State.DEFEAT
		defeated.emit(self)
		return

	combo_count += 1
	combo_timer = 1.2
	say_random_hit()

	if attack_state == State.SPECIAL or (blocked == false and damage >= KICK_DAMAGE and randf() < 0.35):
		state = State.DOWN
		state_timer = 0.0
		velocity = Vector3(-facing * 5.0, 4.0, 0)
		invulnerable = true
		get_tree().create_timer(1.2).timeout.connect(func(): invulnerable = false)
	elif blocked:
		state = State.STUN
		state_timer = 0.0
		get_tree().create_timer(0.25).timeout.connect(_to_idle)
	else:
		state = State.HIT
		state_timer = 0.0
		velocity = Vector3(-facing * 3.0, 0, 0)
		get_tree().create_timer(0.32).timeout.connect(_to_idle)

func _to_idle() -> void:
	if state == State.DEFEAT or state == State.DANCE:
		return
	state = State.IDLE
	state_timer = 0.0
	hit_active = false
	hit_done = false

func _apply_gravity(delta: float) -> void:
	if not is_on_floor():
		velocity.y -= GRAVITY * delta

# ---------- input ----------
func _move_input() -> Vector2:
	if touch_move.length() > 0.1:
		return touch_move
	var x := 0.0
	var y := 0.0
	if is_p1:
		if Input.is_action_pressed("p1_left"): x -= 1
		if Input.is_action_pressed("p1_right"): x += 1
		if Input.is_action_pressed("p1_up"): y -= 1
		if Input.is_action_pressed("p1_down"): y += 1
	else:
		if Input.is_action_pressed("p2_left"): x -= 1
		if Input.is_action_pressed("p2_right"): x += 1
		if Input.is_action_pressed("p2_up"): y -= 1
		if Input.is_action_pressed("p2_down"): y += 1
	return Vector2(x, y)

func _block_held() -> bool:
	return touch_block or Input.is_action_pressed("p1_block" if is_p1 else "p2_block")

func _jump_pressed() -> bool:
	return Input.is_action_just_pressed("p1_jump" if is_p1 else "p2_jump")

# called from _read_movement? attacks polled in physics for responsiveness
func _unhandled_input(_event: InputEvent) -> void:
	pass

func poll_attacks() -> void:
	# called every physics frame by main to allow just_pressed detection
	if state in [State.DEFEAT, State.DANCE, State.DOWN, State.GETUP, State.HIT, State.STUN]:
		return
	if state == State.PUNCH or state == State.KICK or state == State.SPECIAL:
		return
	var p := "p1_" if is_p1 else "p2_"
	if Input.is_action_just_pressed(p + "punch"):
		_start_attack(State.PUNCH)
	elif Input.is_action_just_pressed(p + "kick"):
		_start_attack(State.KICK)
	elif Input.is_action_just_pressed(p + "special"):
		_start_attack(State.SPECIAL)

func _start_attack(s: State) -> void:
	state = s
	state_timer = 0.0
	hit_active = false
	hit_done = false
	blocking = false
	# face opponent before swinging
	if opponent:
		facing = signf(opponent.global_position.x - global_position.x)
		if facing == 0: facing = 1.0

# ---------- helpers ----------
func _update_facing() -> void:
	if state in [State.PUNCH, State.KICK, State.SPECIAL]:
		rotation.y = lerp_angle(rotation.y, -facing * PI / 2, 0.35)
	elif opponent:
		var want := -signf(opponent.global_position.x - global_position.x) * PI / 2
		rotation.y = lerp_angle(rotation.y, want if opponent.global_position.x != global_position.x else rotation.y, 0.15)

func _animate(_delta: float) -> void:
	# procedural squash/stretch + limb swing
	var t := state_timer
	match state:
		State.PUNCH:
			arm_r.rotation.x = -1.8 * sin(clampf(t / 0.4, 0, 1) * PI)
			arm_r.position.z = 0.55 * sin(clampf(t / 0.4, 0, 1) * PI)
		State.KICK:
			leg_r.rotation.x = -1.6 * sin(clampf(t / 0.55, 0, 1) * PI)
			leg_r.position.z = 0.5 * sin(clampf(t / 0.55, 0, 1) * PI)
		State.SPECIAL:
			arm_l.rotation.x = -2.2 * sin(clampf(t / 0.7, 0, 1) * PI)
			arm_r.rotation.x = -2.2 * sin(clampf(t / 0.7, 0, 1) * PI)
		State.WALK:
			var w := sin(Time.get_ticks_msec() / 90.0)
			leg_l.rotation.x = w * 0.6
			leg_r.rotation.x = -w * 0.6
			arm_l.rotation.x = -w * 0.4
			arm_r.rotation.x = w * 0.4
		State.BLOCK:
			arm_l.rotation.x = -1.2
			arm_r.rotation.x = -1.2
			arm_l.position.z = 0.3
			arm_r.position.z = 0.3
		_:
			# ease limbs back
			for l in [arm_l, arm_r, leg_l, leg_r]:
				l.rotation.x = lerpf(l.rotation.x, 0.0, 0.2)
				l.position.z = lerpf(l.position.z, 0.0, 0.2)
	# idle breathing
	if state == State.IDLE:
		body_mesh.scale.y = 1.0 + sin(Time.get_ticks_msec() / 400.0) * 0.02

func say_intro() -> void:
	var lines: Array = DIALOGUE["nannua_intro"] if not is_p1 else DIALOGUE["intro"]
	said.emit(self, lines[randi() % lines.size()])

func say_random_hit() -> void:
	var lines: Array = DIALOGUE["hit"]
	said.emit(self, lines[randi() % lines.size()])

func say_win() -> void:
	var lines: Array = DIALOGUE["win"]
	said.emit(self, lines[0] if is_p1 else lines[1])

func dance() -> void:
	state = State.DANCE
	state_timer = 0.0

func respawn(pos: Vector3) -> void:
	health = MAX_HEALTH
	health_changed.emit(health, MAX_HEALTH)
	global_position = pos
	velocity = Vector3.ZERO
	rotation = Vector3.ZERO
	state = State.IDLE
	state_timer = 0.0
	invulnerable = false
	blocking = false
