# Windows / VS2026 工程使用说明

工程文件已生成：

| 文件 | 作用 |
|------|------|
| `learnvk.sln` | VS 解决方案 |
| `learnvk.vcxproj` | C++ 工程 (PlatformToolset v145) |
| `learnvk.vcxproj.filters` | 解决方案资源管理器分组 |

## 1. 安装依赖

### 1.1 Vulkan SDK
- 下载：https://vulkan.lunarg.com/sdk/home#windows
- 安装时勾选 "Register SDK with CMake" 或确保安装器设置了 `VULKAN_SDK` 环境变量
- 安装完成后验证：打开 cmd 输入 `echo %VULKAN_SDK%`，应能看到类似 `C:\VulkanSDK\1.4.x.x`

### 1.2 GLFW (手动)
- 下载预编译版：https://www.glfw.org/download.html (选 **Windows pre-built binaries** for Visual Studio)
- 解压到任意位置，比如 `D:\libs\glfw-3.4`，**路径里不要有中文和空格**

## 2. 配路径（不需要全局环境变量）

所有第三方库路径都集中在 `learnvk.props` 这一个文件里：

```
learnvk/
├── learnvk.props      ← 改这里,只改这里
├── learnvk.vcxproj
├── learnvk.sln
└── ...
```

打开 `learnvk.props`，编辑：

```xml
<GlfwPath>D:\miao_code\learnvk\glfw-3.4.bin.WIN64</GlfwPath>   ← 你的 GLFW 解压根目录
```

`GlfwInclude` 和 `GlfwLib` 一般不用改，除非你的 GLFW 版本 lib 子目录是 `lib-vc2019` 之类的老名字。

Vulkan SDK 优先读安装器自动设置的 `VULKAN_SDK` 环境变量；如果没设，把 props 文件里 `VulkanSdkFallback` 那一行改成你的实际安装路径。

## 3. 打开工程并构建

1. 双击 `learnvk.sln`
2. 顶部配置选 `Debug | x64`（启用 validation layer）或 `Release | x64`
3. 生成 → 生成解决方案 (Ctrl+Shift+B)
4. 调试 → 开始执行 (F5) 即可运行，会看到一个三角形

## 4. 常见问题

**Q: 提示找不到 `vulkan.h` 或 `glfw3.h`**
- 检查 `learnvk.props` 里的 `GlfwPath` / `VulkanSdkPath` 是否正确
- Vulkan SDK 路径区分大小写，注意 `Include` 和 `Lib` 是大写 I 和 L

**Q: 链接时找不到 `glfw3.lib`**
- 确认 GLFW 预编译包里有 `lib-vc2022\glfw3.lib`（动态链接导入库）
- 如果你只有 `lib-vc2022\glfw3_mt.lib`（静态多线程），把工程里 `glfw3.lib` 改成 `glfw3_mt.lib`，并加编译宏 `GLFW_STATIC`（在 `learnvk.vcxproj` 的 `PreprocessorDefinitions` 里加）
- 如果下载的是老版本 GLFW，目录可能是 `lib-vc2019` 之类，改 props 里的 `<GlfwLib>` 值

**Q: 运行时崩溃 / 找不到 `glfw3.dll`**
- 动态链接 GLFW 需要 `glfw3.dll` 在可执行文件同目录
- 工程里的 `glfw3.lib` 是导入库，对应的 `glfw3.dll` 在 GLFW 解压目录的 `lib-vc2022\` 下
- 把 `glfw3.dll` 拷到 `out\build\x64-Debug\` 里，或改用静态库 `glfw3_mt.lib`

**Q: `PlatformToolset v145` 不识别**
- 当前安装的 VS 可能版本不同。打开 .vcxproj，把两处 `v145` 都改成你本机有的工具集
  - VS 2022 = `v143`
  - VS 2019 = `v142`

**Q: 提示 `VK_LAYER_KHRONOS_validation` 不可用**
- Debug 模式 `enableValidationLayers = true`，需要 Vulkan SDK 装了 validation 层
- 安装 SDK 时勾选 "Validation Layers" 组件，或下载完整版安装器
- Release 模式下不会启用 validation，可正常跑

## 5. 目录约定

```
learnvk/
├── learnvk.sln                  ← 打开这个
├── learnvk.vcxproj
├── learnvk.vcxproj.filters
├── learnvk/
│   ├── main.cpp
│   ├── first_app.cpp / .h
│   ├── lve_*.cpp / .hpp
├── shaders/
│   ├── simple_vert.vert         ← GLSL 源码
│   ├── simple_frag.frag
│   ├── simple_vert.vert.spv     ← 编译后的 SPIR-V
│   └── simple_frag.frag.spv
└── learnvk.xcodeproj/           ← Mac 端工程，已存在
```

`.spv` 文件已配置 `CopyToOutputDirectory`，构建时会自动拷到 `out\build\x64-Debug\`，运行时能直接找到。