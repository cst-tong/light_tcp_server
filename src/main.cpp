#include "net/EventLoop"
#include "net/Socket.h"
#include "log/Logger.h"

int main(int argc, char*argv[]) {
	Logger::getInstance().setLogLevel(Logger::DEBUG);
	LOG_INFO("TCP服务器启动");

	try {
		//创建监听socket
		Socket listenSocket;
		listenSocket.createNonBlockint();
		listenSocket.setReuseAddr(true);
		listenSocket.setReusePort(true);
		listenSocket.bind("0.0.0.0", 8888);
		listenSocket.listen();

		//创建主Reactor
		EventLoop mainLoop;
		mainLoop.setMainReactor(true);
		mainLoop.addFd(listenSocket.fd(), EPOLLIN | EPOLLET);//边缘触发
		mainLoop.loop();
	}
	catch (const std::exception& e) {
		LOG_ERROT("服务器异常：0" + string(e.what()));
		return 1;
	}

	LOG_INFO("轻量级TCP服务器停止");
	return 0;
}