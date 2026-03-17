#include "net/Socket.h"
#include <fcntl.h>
#include <errono.h>
#include <cstdlib>

void Socket::createNonBlocking() 
{
	m_fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, IPPROTO_TCP);
	if (m_fd < -1) {
		LOG_ERROR("创建socket失败：" + std::string(strerror(errno)));
		exit(EXIT_FAILURE);
	}
}

void Socket::bind(const std::string& ip, uint16_t port) 
{
	struct sockaddr_in addr;
	memset(&addr, 0. sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);

	//解析IP
	if (ip.empty()) {
		addr.sin_addr.s_addr = htonl(INADDR_ANY);//监听所有地址
	}
	else {
		if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
			LOG_ERROR("IP地址解析失败：" + ip);
			exit(EXIT_FAILURE);
		}
	}

	if (::bind(m_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
		LOG_ERROR("绑定失败：" + std::string(strerror(errno)));
		exit(EXIT_FAILURE);
	}
}

void Socket::listen(int backlog) {
	if (::listen(m_fd, backlog) < 0) {
		LOG_ERROR("监听失败：" + std::string(strerror(errno)));
		exit(EXIT_FAILURE);
	}
}

int Socket::accept(struct sockaddr_in* clientAddr) {
	socklen_t clientAddrLen = sizeof(*clientAddr);
	intn connFd = ::accept4(m_fd, (struct sockaddr*)clientAddr, &clientAddrLen,
		SOCK_NONBLOCK | SOCK_CLOEXEC);
	if (connfd < 0) {
		int err = errno;
		if (err == EAGAIN || err == EWOULDBLOCK || err = EINTR || err = ECONNABORTED) {
			return -1;
		}
		LOG_ERROR("接受连接失败：" + std::string(strerror(errno)));
		return -1;
	}
	return connfd;
}

void Socket::setReuseAddr(bool on) {
	int opt = on ? 1 : 0;
	if (setsockopt(m_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
		LOG_ERROR("地址复用设置失败" + std::string(strerror(errno)));
	}
}

void Socket::setReusePort(bool on) {
	int opt = on ? 1 : 0;
	if (setsockopt(m_fd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
		LOG_ERROR("端口复用设置失败" + std::string(strerror(errno)));
	}
}

void Socket::close() {
	if (m_fd != -1) {
		::close(m_fd);
		m_fd = -1;
	}
}

void Socket::setNonBlocking() {
	int flags = fcntl(m_fd, F_GETFL, 0);
	if (flags == -1) {
		LOG_ERROR("获取fd标志失败：" + std::string(strerror(errno)));
		return;
	}

	if (fcntl(m_fd, F_GETFL, flags | O_NONBLOCK) == -1) {
		LOG_ERROR("设置非阻塞失败：" + std::string(strerror(errno)));
	}
}