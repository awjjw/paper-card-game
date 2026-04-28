# Card Requirement One Demo

`cocos2d-x 3.17` 纸牌程序设计样例工程。

## 当前实现

- 固定配置关卡：`Resources/configs/levels/level_1.json` 到 `level_3.json`
- 选关入口、重开、回退
- 桌面牌差 `1` 消除规则
- 备用牌堆翻到基础牌堆
- 多步回退动画
- `models` 层 JSON 序列化/反序列化支持

## 目录

- `Classes/`：运行时代码
- `Resources/`：关卡配置和卡牌资源
- `docs/程序设计说明.md`：结构说明和文档对齐说明
- `proj.win32/`：Win32 启动工程

## 构建说明

如果本地已经安装 `cocos2d-x 3.17.2`，可以直接使用仓库中的 `CMakeLists.txt` 和 `CMakePresets.json` 构建。

Win32 Debug 示例：

```powershell
cmake --preset win32-debug
cmake --build build/win32-debug --config Debug --target CardRequirementOneDemo --clean-first --parallel 1
```

生成的可执行文件默认位于：

`build/win32-debug/bin/CardRequirementOneDemo/Debug/CardRequirementOneDemo.exe`
