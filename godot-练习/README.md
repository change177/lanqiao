# Godot 练习（05–06 课）

> 从 D:\deep work\godot-教学 项目复制过来的片段，只存能看的代码，不含引擎缓存。
> 完整工程在本地那个目录，这里当"存档 / 方便手机看"。

## 文件

| 文件 | 对应课 | 内容 |
|---|---|---|
| script/game_state.gd | 01–05 | Autoload 全局状态：设置项（带 setter + dirty 标记）、3 存档槽、JSON 存取 |
| script/06_打字机.gd | 06 | Tween 打字机 + 点击推进 |
| scenes/06_打字机.tscn | 06 | Control（mouse_filter=IGNORE）+ Label（唯一名 %正文） |

## 05 课要点（存档）

- user:// 和 es:// 的区别：前者可写，映射到 %APPDATA%\Godot\app_userdata\<项目名>\
- FileAccess.open 失败返回 **null**，必须判空
- 写和读在同一个函数里时，写完要 .close() 才落盘
- 多槽 = 路径参数化：槽路径(槽号) 用 "/slot_%d.dat" % 槽号
- 读旧档一律 data.get(键, 默认值)，不要 data[键]
- store_var 保留类型但人看不懂；JSON 能看懂但数字全变 float，要 int()

## 06 课要点（打字机 / 输入）

- 打字机不是逐字拼接，是 	ext 一次设好 + isible_ratio 从 0 补到 1
- Tween 的起点是"**现在的值**"，所以必须先 isible_ratio = 0.0
- 重播前要 kill() 旧 tween，否则字来回闪
- Control 默认 mouse_filter = STOP，会吃掉点击 → 全屏装饰层必须设 **IGNORE**
- 用 _unhandled_input 而不是 _input：按钮先挑，剩下的空白点击才推进台词
- 处理后要 get_viewport().set_input_as_handled()，否则一次点击触发两次

## 还没做

- 06 练习 B 的「打字中点击 → 立刻全显」（需要 正在打字 状态 + 补全()）
- 06 练习 C：自动播放