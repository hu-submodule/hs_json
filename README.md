# hs_json

## 介绍

- 该模块是基于[ nlohmann/json 库](https://github.com/nlohmann/json)封装的日志模块
- 编写时 `nlohmann/json` 版本为 3.12.0

## 使用说明

- 具体使用方式参考[示例代码](https://github.com/hu-submodule-demo/hs_json_demo)
- 该模块依赖于 `nlohmann/json` 库，需要在外部包含 `nlohmann/json` 库源码。若使用 CMake 编译，还需要通过 `HS_NLOHMANN_JSON_INCLUDE_DIR` 宏指定 `nlohmann/json` 库源码路径
