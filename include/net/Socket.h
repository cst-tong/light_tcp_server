#ifndef SOCKET_H
#define SOCKET_H

#include "log/Logger.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

class Socket {
pupblic:
	//构造和析构函数体极简单，同时网络编程中会频繁创建/销毁socket对象调用频率极高。因此使用内联函数提升程序的性能


	//创建空的Socket对象
	Socket():m_fd(-1){}

	//用已有fd创建
	explicit Socket(int fd):m_fd(fd){}

	//禁止拷贝
	Socket(const Socket&) = delete;
	Socket& operator=(const Socket&) = delete;

	//移动拷贝和赋值
	Socket(Socket&& other) noexcept :m_fd(other.m_fd) {
		other.m_fd = -1;
	}
	Socket& operator=(Socket&& other)noexcept :m_fd(other.fd) {
		if (this != &other) {
			close();
			m_fd = other.m_fd;
			other.m_fd = -1;
		}
		return *this;
	}

	~Socket() {
		close();
	}

	// 创建TCP socket
	void createNonBlocking();
	//绑定
	void bind(const std::string& ip, uint16_t port);
	//监听
	void listen(int backlog = 1024);
	// 接受连接
	int accept(struct sockaddr_in* clientAddr);
	//设置地址复用
	void setReuseAddr(bool on);
	//设置端口复用
	void setReusePort(bool on);
	//设置非阻塞
	void setNonBlocking();
	//获取fd
	int fd()const { return m_fd }
	//关闭fd
	void close();

private:
	int m_fd;
};

#endif