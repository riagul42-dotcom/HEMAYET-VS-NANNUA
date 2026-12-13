extends Node3D
## HEMAYET VS NANNUA — main scene: builds village arena, fighters, camera, HUD.

const FighterScript := preload("res://scripts/fighter.gd")
const FONT_PATH := "res://assets/fonts/NotoSansBengali.ttf"

const ARENA_RADIUS := 16.0
const ROUND_TIME := 120.0
const ROUNDS_TO_WIN := 2

var p1: Fighter
var p2: Fighter
var cam: Camera3D

# match state
var round_number := 1
var p1_wins := 0
var p2_wins := 0
var time_left := ROUND_TIME
var match_over := false
var round_pause := 0.0

# HUD
var hud: CanvasLayer
var hp1_bar: ProgressBar
var hp2_bar: ProgressBar
var timer_label: Label
var round_label: Label
var banner_label: Label
var dialogue_label: Label
var dialogue_timer := 0.0
var font: FontFile
var touch_ui: Control

func _ready() -> void:
	font = load(FONT_PATH)
	_build_environment()
	_build_village()
	_spawn_fighters()
	_build_camera()
	_build_hud()
	_start_round()

# ================= WORLD =================
func _mat(color: Color, rough := 0.9) -> StandardMaterial3D:
	var m := StandardMaterial3D.new()
	m.albedo_color = color
	m.roughness = rough
	return m

func _box(parent: Node3D, pos: Vector3, size: Vector3, color: Color, rot_y := 0.0) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var b := BoxMesh.new()
	b.size = size
	mi.mesh = b
	mi.material_override = _mat(color)
	mi.position = pos
	mi.rotation.y = rot_y
	parent.add_child(mi)
	return mi

func _cyl(parent: Node3D, pos: Vector3, radius: float, height: float, color: Color, top_r := -1.0) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var c := CylinderMesh.new()
	c.top_radius = radius if top_r < 0 else top_r
	c.bottom_radius = radius
	c.height = height
	mi.mesh = c
	mi.material_override = _mat(color)
	mi.position = pos
	parent.add_child(mi)
	return mi

func _sphere(parent: Node3D, pos: Vector3, radius: float, color: Color) -> MeshInstance3D:
	var mi := MeshInstance3D.new()
	var s := SphereMesh.new()
	s.radius = radius
	s.height = radius * 2
	mi.mesh = s
	mi.material_override = _mat(color)
	mi.position = pos
	parent.add_child(mi)
	return mi

func _build_environment() -> void:
	var we := WorldEnvironment.new()
	var env := Environment.new()
	env.background_mode = Environment.BG_SKY
	env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	env.ambient_light_color = Color(0.55, 0.65, 0.8)
	env.ambient_light_energy = 0.7
	var sky := Sky.new()
	var sky_mat := ProceduralSkyMaterial.new()
	sky.sky_material = sky_mat
	env.sky = sky
	we.environment = env
	add_child(we)

	var sun := DirectionalLight3D.new()
	sun.rotation_degrees = Vector3(-50, -30, 0)
	sun.light_energy = 1.1
	sun.shadow_enabled = true
	add_child(sun)

func _build_village() -> void:
	# ground grass
	var ground := MeshInstance3D.new()
	var plane := PlaneMesh.new()
	plane.size = Vector2(200, 200)
	ground.mesh = plane
	ground.material_override = _mat(Color(0.25, 0.55, 0.22))
	add_child(ground)

	# arena dirt floor
	_cyl(self, Vector3(0, 0.05, 0), ARENA_RADIUS, 0.1, Color(0.55, 0.42, 0.28))
	# arena boundary ring (white-ish)
	_cyl(self, Vector3(0, 0.12, 0), ARENA_RADIUS + 0.4, 0.06, Color(0.9, 0.88, 0.8))

	# dirt road through arena
	_box(self, Vector3(0, 0.1, 0), Vector3(44, 0.08, 5), Color(0.5, 0.38, 0.25))

	# ---- rice paddies (both sides) ----
	for side in [-1, 1]:
		for i in range(10):
			var z := -22.0 + i * 5.0
			_box(self, Vector3(side * 30.0, 0.3, z), Vector3(12, 0.5, 2.2), Color(0.2, 0.6, 0.18))
			_box(self, Vector3(side * 30.0, 0.15, z + 1.6), Vector3(12, 0.25, 0.7), Color(0.15, 0.4, 0.65))

	# ---- pond (left/back) ----
	_cyl(self, Vector3(-34, 0.1, -8), 7, 0.15, Color(0.2, 0.45, 0.75))
	# bamboo bridge planks
	for i in range(6):
		_box(self, Vector3(-29 + i * 1.5, 0.7, -8), Vector3(1.3, 0.15, 4), Color(0.6, 0.45, 0.25))
	_box(self, Vector3(-25.5, 0.5, -10.2), Vector3(9, 0.3, 0.4), Color(0.55, 0.4, 0.22))
	_box(self, Vector3(-25.5, 0.5, -5.8), Vector3(9, 0.3, 0.4), Color(0.55, 0.4, 0.22))

	# ---- houses ----
	_house(Vector3(-26, 0, -26), 0.3)
	_house(Vector3(30, 0, -24), -0.2)
	_house(Vector3(0, 0, -38), 0.0)

	# ---- bamboo groves ----
	for pos in [Vector3(-44, 0, -14), Vector3(46, 0, 8), Vector3(-16, 0, 30), Vector3(22, 0, 34), Vector3(-48, 0, 22), Vector3(48, 0, -20)]:
		for j in range(4):
			_cyl(self, pos + Vector3(j * 0.9, 4, 0), 0.12, 8, Color(0.55, 0.75, 0.3))
		_box(self, pos + Vector3(1.4, 7.6, 0), Vector3(2.8, 0.15, 0.15), Color(0.5, 0.7, 0.28))

	# ---- haystacks ----
	_cyl(self, Vector3(-14, 2.5, -14), 2.2, 5, Color(0.85, 0.75, 0.45), 0.1)
	_cyl(self, Vector3(18, 2.2, 16), 1.9, 4.4, Color(0.8, 0.7, 0.42), 0.1)

	# ---- trees ----
	_tree(Vector3(-32, 0, 12))
	_tree(Vector3(32, 0, -12))
	_tree(Vector3(14, 0, 30))
	_tree(Vector3(-20, 0, -30))

	# ---- spectators (simple villagers around arena) ----
	for i in range(10):
		var a := i * TAU / 10.0
		var r := ARENA_RADIUS + 4.0
		var vpos := Vector3(cos(a) * r, 0, sin(a) * r * 0.7)
		if absf(vpos.x) > 26: vpos.x = signf(vpos.x) * 26
		_villager(vpos, i)

func _house(pos: Vector3, rot_y: float) -> void:
	var h := Node3D.new()
	h.position = pos
	h.rotation.y = rot_y
	add_child(h)
	_box(h, Vector3(0, 2, 0), Vector3(7, 4, 6), Color(0.65, 0.5, 0.35))
	# prism roof
	var roof := MeshInstance3D.new()
	var prism := PrismMesh.new()
	prism.size = Vector3(7.6, 2.6, 6.6)
	roof.mesh = prism
	roof.material_override = _mat(Color(0.45, 0.3, 0.18))
	roof.position.y = 5.0
	roof.rotation.y = PI / 4
	h.add_child(roof)
	_box(h, Vector3(0, 1, -3.05), Vector3(1.4, 2.2, 0.2), Color(0.3, 0.2, 0.12))

func _tree(pos: Vector3) -> void:
	_cyl(self, pos + Vector3(0, 2.5, 0), 0.3, 5, Color(0.4, 0.28, 0.16))
	_sphere(self, pos + Vector3(0, 6, 0), 2.6, Color(0.15, 0.5, 0.18))
	_sphere(self, pos + Vector3(1.5, 5, 0.8), 1.6, Color(0.2, 0.58, 0.2))

func _villager(pos: Vector3, i: int) -> void:
	var cols := [Color(0.8, 0.7, 0.6), Color(0.5, 0.5, 0.55), Color(0.7, 0.5, 0.4), Color(0.4, 0.6, 0.7)]
	_cyl(self, pos + Vector3(0, 0.8, 0), 0.3, 1.6, cols[i % cols.size()])
	_sphere(self, pos + Vector3(0, 1.9, 0), 0.26, Color(0.85, 0.65, 0.5))

# ================= FIGHTERS =================
func _spawn_fighters() -> void:
	p1 = FighterScript.new()
	p1.name = "Hemayet"
	p1.fighter_name = "Hemayet"
	p1.is_p1 = true
	p1.position = Vector3(-4, 0.1, 0)
	add_child(p1)

	p2 = FighterScript.new()
	p2.name = "Nannua"
	p2.fighter_name = "Nannua"
	p2.is_p1 = false
	p2.position = Vector3(4, 0.1, 0)
	add_child(p2)

	p1.opponent = p2
	p2.opponent = p1
	p1.health_changed.connect(_on_health_changed.bind(p1))
	p2.health_changed.connect(_on_health_changed.bind(p2))
	p1.defeated.connect(_on_defeated.bind(p1))
	p2.defeated.connect(_on_defeated.bind(p2))
	p1.said.connect(_on_said)
	p2.said.connect(_on_said)

# ================= CAMERA =================
func _build_camera() -> void:
	cam = Camera3D.new()
	cam.fov = 55
	cam.current = true
	add_child(cam)

func _update_camera(delta: float) -> void:
	if not p1 or not p2:
		return
	var mid := (p1.global_position + p2.global_position) * 0.5
	var sep := Vector2(p1.global_position.x - p2.global_position.x, p1.global_position.z - p2.global_position.z).length()
	var dist := clampf(7.0 + sep * 0.55, 8.0, 20.0)
	var desired := mid + Vector3(0, dist * 0.55 + 3.5, dist * 0.8)
	cam.global_position = cam.global_position.lerp(desired, 1.0 - pow(0.001, delta))
	cam.look_at(mid + Vector3(0, 1.2, 0), Vector3.UP)

# ================= HUD =================
func _build_hud() -> void:
	hud = CanvasLayer.new()
	add_child(hud)

	# top bar background
	var top := ColorRect.new()
	top.color = Color(0, 0, 0, 0.55)
	top.set_anchors_preset(Control.PRESET_TOP_WIDE)
	top.offset_bottom = 90
	hud.add_child(top)

	# P1 health (left)
	var hp1_bg := ColorRect.new()
	hp1_bg.color = Color(0.1, 0.1, 0.1)
	hp1_bg.position = Vector2(30, 25)
	hp1_bg.size = Vector2(420, 26)
	hud.add_child(hp1_bg)
	hp1_bar = ProgressBar.new()
	hp1_bar.min_value = 0
	hp1_bar.max_value = 100
	hp1_bar.value = 100
	hp1_bar.position = Vector2(30, 25)
	hp1_bar.size = Vector2(420, 26)
	var fill1 := StyleBoxFlat.new()
	fill1.bg_color = Color(0.2, 0.85, 0.3)
	hp1_bar.add_theme_stylebox_override("fill", fill1)
	var bg1 := StyleBoxFlat.new()
	bg1.bg_color = Color(0.08, 0.08, 0.08)
	hp1_bar.add_theme_stylebox_override("background", bg1)
	hud.add_child(hp1_bar)

	# P2 health (right)
	var hp2_bg := ColorRect.new()
	hp2_bg.color = Color(0.1, 0.1, 0.1)
	hp2_bg.set_anchors_preset(Control.PRESET_TOP_RIGHT)
	hp2_bg.position = Vector2(-450, 25)
	hp2_bg.size = Vector2(420, 26)
	hud.add_child(hp2_bg)
	hp2_bar = ProgressBar.new()
	hp2_bar.min_value = 0
	hp2_bar.max_value = 100
	hp2_bar.value = 100
	hp2_bar.set_anchors_preset(Control.PRESET_TOP_RIGHT)
	hp2_bar.position = Vector2(-450, 25)
	hp2_bar.size = Vector2(420, 26)
	var fill2 := StyleBoxFlat.new()
	fill2.bg_color = Color(0.9, 0.25, 0.2)
	hp2_bar.add_theme_stylebox_override("fill", fill2)
	hp2_bar.add_theme_stylebox_override("background", bg1)
	hud.add_child(hp2_bar)

	# names
	_label(Vector2(30, 55), "হেমায়েত", 20, Color(0.5, 1, 0.6))
	var n2 := _label(Vector2.ZERO, "নান্নুয়া", 20, Color(1, 0.6, 0.5))
	n2.set_anchors_preset(Control.PRESET_TOP_RIGHT)
	n2.position = Vector2(-120, 55)

	# timer center
	timer_label = _label(Vector2(620, 22), "2:00", 34, Color.YELLOW)
	timer_label.set_anchors_preset(Control.PRESET_CENTER_TOP)
	timer_label.position = Vector2(-40, 18)

	# round score
	round_label = _label(Vector2.ZERO, "রাউন্ড ১", 18, Color.WHITE)
	round_label.set_anchors_preset(Control.PRESET_CENTER_TOP)
	round_label.position = Vector2(-60, 62)

	# big banner (round end / winner)
	banner_label = _label(Vector2.ZERO, "", 52, Color.YELLOW)
	banner_label.set_anchors_preset(Control.PRESET_CENTER)
	banner_label.position = Vector2(-300, -160)
	banner_label.size = Vector2(600, 100)
	banner_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER

	# dialogue subtitle
	dialogue_label = _label(Vector2.ZERO, "", 24, Color(1, 1, 0.7))
	dialogue_label.set_anchors_preset(Control.PRESET_CENTER_BOTTOM)
	dialogue_label.position = Vector2(-400, -110)
	dialogue_label.size = Vector2(800, 40)
	dialogue_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER

	_build_touch_ui()

func _label(pos: Vector2, text: String, size: int, color: Color) -> Label:
	var l := Label.new()
	l.text = text
	l.add_theme_font_size_override("font_size", size)
	l.add_theme_color_override("font_color", color)
	if font:
		l.add_theme_font_override("font", font)
	l.position = pos
	hud.add_child(l)
	return l

func _touch_button(pos: Vector2, size: Vector2, text: String, action: String, parent_p: int) -> void:
	var b := Button.new()
	b.text = text
	b.position = pos
	b.size = size
	b.add_theme_font_size_override("font_size", 18)
	b.pressed.connect(func(): _on_touch(action, true, parent_p))
	b.button_up.connect(func(): _on_touch(action, false, parent_p))
	b.button_down.connect(func(): _on_touch(action, true, parent_p))
	parent_touch.add_child(b)

var parent_touch: Control

func _build_touch_ui() -> void:
	# touch controls: P1 left half, P2 right half — visible on touch devices
	touch_ui = Control.new()
	touch_ui.set_anchors_preset(Control.PRESET_FULL_RECT)
	touch_ui.mouse_filter = Control.MOUSE_FILTER_IGNORE
	hud.add_child(touch_ui)
	parent_touch = touch_ui

	# P1 buttons (bottom-left)
	_touch_button(Vector2(30, 560), Vector2(90, 60), "PUNCH", "punch", 1)
	_touch_button(Vector2(130, 560), Vector2(90, 60), "KICK", "kick", 1)
	_touch_button(Vector2(30, 500), Vector2(90, 50), "JUMP", "jump", 1)
	_touch_button(Vector2(130, 500), Vector2(90, 50), "BLOCK", "block", 1)
	_touch_button(Vector2(230, 560), Vector2(90, 60), "SPECIAL", "special", 1)
	# P1 dpad (bottom-left)
	_dpad(Vector2(20, 380), 1)
	# P2 dpad (bottom-right)
	_dpad(Vector2(1080, 380), 2)

	# P2 buttons (bottom-right, above dpad)
	_touch_button(Vector2(980, 600), Vector2(90, 60), "PUNCH", "punch", 2)
	_touch_button(Vector2(1080, 600), Vector2(90, 60), "KICK", "kick", 2)
	_touch_button(Vector2(980, 540), Vector2(90, 50), "JUMP", "jump", 2)
	_touch_button(Vector2(1080, 540), Vector2(90, 50), "BLOCK", "block", 2)
	_touch_button(Vector2(1180, 600), Vector2(90, 60), "SPECIAL", "special", 2)

	# Only show touch UI when a touch is used
	touch_ui.visible = false

func _dpad(origin: Vector2, who: int) -> void:
	var acts := {
		"left": Vector2(0, 1), "right": Vector2(2, 1),
		"up": Vector2(1, 0), "down": Vector2(1, 2),
	}
	var labels := {"left": "◀", "right": "▶", "up": "▲", "down": "▼"}
	for act in acts:
		var cell: Vector2 = acts[act]
		var b := Button.new()
		b.text = labels[act]
		b.position = origin + Vector2(cell.x * 85, cell.y * 85)
		b.size = Vector2(80, 80)
		b.add_theme_font_size_override("font_size", 24)
		var a: String = act
		b.button_down.connect(func(): _touch_dir(a, who, true))
		b.button_up.connect(func(): _touch_dir(a, who, false))
		touch_ui.add_child(b)

func _on_touch(action: String, pressed: bool, who: int) -> void:
	# route to fighter
	var f: Fighter = p1 if who == 1 else p2
	if not f: return
	match action:
		"punch":
			if pressed: f._start_attack(Fighter.State.PUNCH)
		"kick":
			if pressed: f._start_attack(Fighter.State.KICK)
		"special":
			if pressed: f._start_attack(Fighter.State.SPECIAL)
		"jump":
			if pressed and f.is_on_floor() and f.state not in [Fighter.State.DEFEAT, Fighter.State.DOWN, Fighter.State.HIT, Fighter.State.STUN]:
				f.velocity.y = Fighter.JUMP_VELOCITY
				f.state = Fighter.State.JUMP
				f.state_timer = 0.0
		"block":
			f.touch_block = pressed
			f.blocking = pressed

var touch_dirs := {1: {"left": false, "right": false, "up": false, "down": false},
	2: {"left": false, "right": false, "up": false, "down": false}}

func _touch_dir(act: String, who: int, pressed: bool) -> void:
	touch_dirs[who][act] = pressed
	var f: Fighter = p1 if who == 1 else p2
	if not f: return
	var v := Vector2.ZERO
	if touch_dirs[who]["left"]: v.x -= 1
	if touch_dirs[who]["right"]: v.x += 1
	if touch_dirs[who]["up"]: v.y -= 1
	if touch_dirs[who]["down"]: v.y += 1
	f.touch_move = v

# ================= MATCH LOGIC =================
func _start_round() -> void:
	round_number = 1
	p1_wins = 0
	p2_wins = 0
	_begin_round()

func _begin_round() -> void:
	time_left = ROUND_TIME
	match_over = false
	round_pause = 0.0
	p1.respawn(Vector3(-4, 0.1, 0))
	p2.respawn(Vector3(4, 0.1, 0))
	_update_round_label()
	banner_label.text = "রাউন্ড " + _bn_num(round_number)
	banner_label.modulate.a = 1.0
	get_tree().create_timer(1.2).timeout.connect(func(): banner_label.text = "")

func _bn_num(n: int) -> String:
	var nums := ["১", "২", "৩"]
	return nums[clampi(n - 1, 0, 2)]

func _update_round_label() -> void:
	round_label.text = "রাউন্ড " + _bn_num(round_number) + "   " + str(p1_wins) + " - " + str(p2_wins)

func _process(delta: float) -> void:
	if p1 and p2:
		p1.poll_attacks()
		p2.poll_attacks()
	_update_camera(delta)

	# timer
	if not match_over and round_pause <= 0.0:
		time_left -= delta
		var s := int(ceil(time_left))
		timer_label.text = "%d:%02d" % [s / 60, s % 60]
		if time_left <= 0.0:
			_end_round_by_time()

	# dialogue fade
	if dialogue_timer > 0.0:
		dialogue_timer -= delta
		if dialogue_timer <= 0.0:
			dialogue_label.text = ""

	# round pause countdown
	if round_pause > 0.0:
		round_pause -= delta
		if round_pause <= 0.0:
			_after_round_pause()

	# touch UI is revealed on first touch in _unhandled_input

func _on_health_changed(current: float, _max: float, f: Fighter) -> void:
	if f.is_p1:
		hp1_bar.value = current
	else:
		hp2_bar.value = current

func _on_defeated(f: Fighter) -> void:
	if match_over or round_pause > 0.0:
		return
	var winner: Fighter = p2 if f.is_p1 else p1
	if f.is_p1: p2_wins += 1
	else: p1_wins += 1
	_update_round_label()
	winner.dance()
	round_pause = 2.5
	banner_label.text = "K.O.!"
	if p1_wins >= ROUNDS_TO_WIN or p2_wins >= ROUNDS_TO_WIN:
		match_over = true
		banner_label.text = ""
		get_tree().create_timer(0.8).timeout.connect(func():
			banner_label.text = "হেমায়েত বিজয়ী!" if winner.is_p1 else "নান্নুয়া বিজয়ী!"
			banner_label.add_theme_font_size_override("font_size", 64)
		)
	else:
		get_tree().create_timer(2.5).timeout.connect(func():
			round_number += 1
			_begin_round()
		)

func _end_round_by_time() -> void:
	# higher health wins
	var w := p1 if p1.health >= p2.health else p2
	if p1.health >= p2.health: p1_wins += 1
	else: p2_wins += 1
	_update_round_label()
	w.dance()
	round_pause = 2.5
	banner_label.text = "সময় শেষ!"
	if p1_wins >= ROUNDS_TO_WIN or p2_wins >= ROUNDS_TO_WIN:
		match_over = true
		get_tree().create_timer(0.8).timeout.connect(func():
			banner_label.text = "হেমায়েত বিজয়ী!" if w.is_p1 else "নান্নুয়া বিজয়ী!"
			banner_label.add_theme_font_size_override("font_size", 64)
		)
	else:
		round_number += 1
		get_tree().create_timer(2.5).timeout.connect(_begin_round)

func _after_round_pause() -> void:
	pass

func _on_said(f: Fighter, text: String) -> void:
	dialogue_label.text = ("হেমায়েত: " if f.is_p1 else "নান্নুয়া: ") + text
	dialogue_timer = 3.0

func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed("restart_match"):
		get_tree().reload_current_scene()
	# reveal touch UI on first touch
	if event is InputEventScreenTouch and event.pressed:
		touch_ui.visible = true
