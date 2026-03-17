项目名称：轻量级 TCP 服务器（仿 muduo 核心）
技术栈：C++11+ + Linux 网络编程（epoll + 线程池） + 面向对象设计 + CMake编译
功能：
	- 基于 Reactor 模型（主 Reactor 负责监听连接，子 Reactor 负责处理读写）；
	- 实现线程池（固定线程数，处理业务逻辑）；
	- 支持 TCP 长连接、心跳检测；
	- 接入 MySQL，实现简单的用户注册 / 登录功能（存储用户名 / 密码）；
	- 日志模块（按级别输出日志：DEBUG/INFO/ERROR，写入文件）。
	- 核心亮点：体现网络编程、多线程、MySQL、面向对象设计能力

	目录结构
light_tcp_server/
├── src/
│   ├── net/
│   ├── thread/
│   ├── db/
│   ├── log/
│   ├── util/
│   └── main.cpp
├── include/
│   ├── net/
│   ├── thread/
│   ├── db/
│   ├── log/
│   └── util/
├── log/
├── CMakeLists.txt
└── README.md