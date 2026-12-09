extends Node
## GameState —— 全局单例（Autoload）
##
## 这里放两类「跨场景不能丢」的东西，但它们存两个不同的文件：
##   1) 设置项 preferences → user://settings.cfg   （玩家偏好：速度、音量、全屏）
##   2) 进度   progress    → user://save_01.dat    （立场值、章节、解锁）
##
## 为什么分开：读档不应该把玩家的音量改掉，改设置也不应该覆盖存档。
##
## 用法：任何脚本里直接写 GameState.text_speed / GameState.stance
## 注册：项目设置 → 全局(Autoload) → 路径 res://global.tscn，节点名 GameState

# ============================================================
# 一、设置项（偏好）
# ============================================================
const SETTINGS_PATH := "user://settings.cfg"

## 打字机速度：字/秒
var text_speed := 35.0:
	set(value):
		text_speed = clampf(value, 5.0, 200.0)
		_mark_dirty()

## 自动模式：每句打完后停留几秒
var auto_delay := 1.2:
	set(value):
		auto_delay = clampf(value, 0.3, 5.0)
		_mark_dirty()

## 音量都用 0.0 ~ 1.0，写进总线时再转 dB
var bgm_volume := 0.8:
	set(value):
		bgm_volume = clampf(value, 0.0, 1.0)
		_apply_bus_volume("BGM", bgm_volume)
		_mark_dirty()

var se_volume := 1.0:
	set(value):
		se_volume = clampf(value, 0.0, 1.0)
		_apply_bus_volume("SE", se_volume)
		_mark_dirty()

## 全屏（改值即生效）
var fullscreen := false:
	set(value):
		fullscreen = value
		_apply_fullscreen()
		_mark_dirty()

## 快进时是否连没读过的也跳（一般保持 false）
var skip_unread := false:
	set(value):
		skip_unread = value
		_mark_dirty()
var ui_scale := 1.25:
	set (value):
		ui_scale=clamp(value,0.8,1.5);
		_mark_dirty()
var _settings_dirty := false
# ============================================================
# 二、进度（存档）
# ============================================================
const 存档目录 := "user://saves"
const SAVE_VERSION := 1

## 主角固定为男性，原「开局男女二选一」已取消，所以不再是存档变量。
## 角色表 key / 立绘目录名；文案里代词固定用「他」。
const PROTAGONIST_ID := "victor"
const PROTAGONIST_NAME := "维克多"

## 立场值：第 1~3 章各一次主分支 A +1 / B -1 / C 0，范围 -3 ~ +3
var stance := 0
## 事件旗标，如 {"met_ella": true}
var flags := {}
## 当前章（1~4）与当前指令位置
var chapter := 1
var line_index := 0

var unlocked_cgs: Array[String] = []
var unlocked_endings: Array[String] = []
var achievements: Array[String] = []
var play_seconds := 0.0

# ============================================================
# 生命周期
# ============================================================
func _ready() -> void:
	DirAccess.make_dir_recursive_absolute(存档目录)
	_ensure_bus("BGM")
	_ensure_bus("SE")
	load_settings()
	_apply_fullscreen()
	_apply_bus_volume("BGM", bgm_volume)
	_apply_bus_volume("SE", se_volume)

## 关窗口时把没落盘的设置补上，避免"调了音量下次又变回去"
func _notification(what: int) -> void:
	if what == NOTIFICATION_WM_CLOSE_REQUEST and _settings_dirty:
		save_settings()

# ============================================================
# 三、设置的读写与生效
# ============================================================
func load_settings() -> void:
	var cfg := ConfigFile.new()
	if cfg.load(SETTINGS_PATH) != OK:
		return  # 第一次启动没有这个文件，全部用默认值
	text_speed = float(cfg.get_value("text", "speed", text_speed))
	skip_unread = bool(cfg.get_value("text", "skip_unread", skip_unread))
	auto_delay = float(cfg.get_value("text", "auto_delay", auto_delay))
	bgm_volume = float(cfg.get_value("audio", "bgm", bgm_volume))
	se_volume = float(cfg.get_value("audio", "se", se_volume))
	fullscreen = bool(cfg.get_value("display", "fullscreen", fullscreen))
	ui_scale=float(cfg.get_value("display","ui_scale",ui_scale))
	_settings_dirty = false

func save_settings() -> void:
	var cfg := ConfigFile.new()
	cfg.set_value("text", "speed", text_speed)
	cfg.set_value("text", "skip_unread", skip_unread)
	cfg.set_value("text", "auto_delay", auto_delay)
	cfg.set_value("audio", "bgm", bgm_volume)
	cfg.set_value("audio", "se", se_volume)
	cfg.set_value("display", "fullscreen", fullscreen)
	cfg.set_value("display", "ui_scale", ui_scale)
	if cfg.save(SETTINGS_PATH) != OK:
		push_warning("设置保存失败：" + SETTINGS_PATH)
		return
	_settings_dirty = false

## 恢复出厂设置（改设置页的「恢复默认」按钮用）
func reset_settings() -> void:
	text_speed = 40.0
	auto_delay = 1.2
	bgm_volume = 0.8
	se_volume = 1.0
	fullscreen = false
	skip_unread = false
	save_settings()

func _mark_dirty() -> void:
	_settings_dirty = true

func _apply_fullscreen() -> void:
	if DisplayServer.get_name() == "headless":
		return
	var mode := DisplayServer.WINDOW_MODE_FULLSCREEN if fullscreen \
		else DisplayServer.WINDOW_MODE_WINDOWED
	DisplayServer.window_set_mode(mode)

## 拿总线下标，没有就新建一条（这样不用手动配 default_bus_layout）
func _ensure_bus(bus_name: String) -> int:
	var idx := AudioServer.get_bus_index(bus_name)
	if idx != -1:
		return idx
	AudioServer.add_bus()
	idx = AudioServer.bus_count - 1
	AudioServer.set_bus_name(idx, bus_name)
	AudioServer.set_bus_send(idx, "Master")
	return idx

func _apply_bus_volume(bus_name: String, linear: float) -> void:
	var idx := _ensure_bus(bus_name)
	var db := -80.0 if linear <= 0.001 else linear_to_db(linear)
	AudioServer.set_bus_volume_db(idx, db)

# ============================================================
# 四、存档
# ============================================================
func 槽路径(槽号: int) -> String:
	return 存档目录 + "/slot_%d.dat" % 槽号

func has_save(槽号: int) -> bool:
	return FileAccess.file_exists(槽路径(槽号))

func save_game(槽号: int) -> bool:
	var data := {
		"save_version": SAVE_VERSION,
		"stance": stance,
		"flags": flags,
		"chapter": chapter,
		"line_index": line_index,
		"unlocked_cgs": unlocked_cgs,
		"unlocked_endings": unlocked_endings,
		"achievements": achievements,
		"play_seconds": play_seconds,
		"saved_at": Time.get_unix_time_from_system(),
	}
	var f := FileAccess.open(槽路径(槽号), FileAccess.WRITE)
	if f == null:
		push_warning("存档失败：" + 槽路径(槽号))
		return false
	f.store_var(data)
	f.close()
	return true

func load_game(槽号: int) -> bool:
	if not has_save(槽号):
		return false
	var f := FileAccess.open(槽路径(槽号), FileAccess.READ)
	if f == null:
		return false
	var raw: Variant = f.get_var()
	if typeof(raw) != TYPE_DICTIONARY:
		push_warning("存档损坏，已忽略")
		return false
	var data: Dictionary = raw
	# 全部用 get(键, 默认值)：以后加字段，老存档也能读
	stance = int(data.get("stance", 0))
	flags = data.get("flags", {})
	chapter = int(data.get("chapter", 1))
	line_index = int(data.get("line_index", 0))
	unlocked_cgs.assign(data.get("unlocked_cgs", []))
	unlocked_endings.assign(data.get("unlocked_endings", []))
	achievements.assign(data.get("achievements", []))
	play_seconds = float(data.get("play_seconds", 0.0))
	return true

func delete_save(槽号: int) -> void:
	if has_save(槽号):
		DirAccess.remove_absolute(槽路径(槽号))

func 保存为JSON(槽号: int) -> bool:
	var data := {
		"save_version": SAVE_VERSION,
		"stance": stance,
		"chapter": chapter,
		"line_index": line_index,
		"flags": flags,
		"play_seconds": play_seconds,
	}
	var text := JSON.stringify(data, "\t")
	var f := FileAccess.open(槽路径(槽号), FileAccess.WRITE)
	if f == null:
		push_warning("JSON 保存失败")
		return false
	f.store_string(text)
	f.close()
	return true

func 从JSON读(槽号: int) -> bool:
	if not has_save(槽号):
		return false
	var f := FileAccess.open(槽路径(槽号), FileAccess.READ)
	if f == null:
		return false
	var text := f.get_as_text()
	f.close()

	var parsed: Variant = JSON.parse_string(text)
	if parsed == null:
		push_warning("JSON 解析失败（文件可能被改坏）")
		return false
	if typeof(parsed) != TYPE_DICTIONARY:
		return false

	var data: Dictionary = parsed
	stance = int(data.get("stance", 0))
	chapter = int(data.get("chapter", 1))
	line_index = int(data.get("line_index", 0))
	flags = data.get("flags", {})
	play_seconds = float(data.get("play_seconds", 0.0))
	return true

# ============================================================
# 五、常用小操作（让其它脚本不用直接改数组）
# ============================================================
func add_stance(delta: int) -> void:
	stance = clampi(stance + delta, -3, 3)

func set_flag(key: String, value := true) -> void:
	flags[key] = value

func has_flag(key: String) -> bool:
	return bool(flags.get(key, false))

func unlock_cg(id: String) -> void:
	if not unlocked_cgs.has(id):
		unlocked_cgs.append(id)

func unlock_ending(id: String) -> void:
	if not unlocked_endings.has(id):
		unlocked_endings.append(id)

func unlock_achievement(id: String) -> void:
	if not achievements.has(id):
		achievements.append(id)

func add_play_time(delta: float) -> void:
	play_seconds += maxf(delta, 0.0)
