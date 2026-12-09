extends Control

const 台词 := ["别动。左肩脱臼，肋骨断了两根。",
"再动，断的那根扎进肺里，你就真完了。",
"……听懂了就点头。"]
var 第几句:=0
@onready var 正文: Label = %正文

func _ready() -> void:
	_播放()

func _播放() -> void:
	var 这一句: String = 台词[第几句]
	正文.text = "艾拉：" + 台词[第几句]
	正文.visible_ratio = 0.0
	var t := create_tween()
	t.tween_property(正文, "visible_ratio", 1.0, 这一句.length() / 40.0)
	第几句+=1
func _unhandled_input(event: InputEvent) -> void:
	if not (event is InputEventMouseButton and event.pressed \
			and event.button_index == MOUSE_BUTTON_LEFT):
		return                    # 只处理鼠标左键按下
	_播放()
	get_viewport().set_input_as_handled()   # 告诉 Godot：这个点击我处理了
