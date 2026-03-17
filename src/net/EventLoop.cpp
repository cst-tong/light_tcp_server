#include "net/EventLoop.h"
#include <unistd.h>

EventLoop::EventLoop() :m_running(false), m_threadPool(4), m_isMainReactor(false) {
	//设置回调函数
	m_epoll.setReadCallback([this](int fd) {
		this->handleRead(fd);
		});
	m_epoll.setWriteCallback([this](int fd) {
		this->handleWrite(fd);
		});
	m_epoll.setCloseCallback([this](int fd) {
		this->handleClose(fd);
		});
}

EventLoop::~EventLoop() {
	stop();
}

void EventLoop::loop() {
	m_running = true;
	m_threadId = thread::this_thread.get_id();
	LOG_INFO("EventLoop启动，线程ID:" + std::to_string(m_threadId) + (m_isMainReactor ? "(主Reactor)" : "(从Reactor)"));

	while (m_running) {
		int n = m_epoll.wait(1000);//设置1秒超时
		if (n > 0) {
			handleEvent(n);
		}
		else if (n == 0) {
			//超时，处理心跳检测
			handleHeartbeat();
			continue;
		}
		else {
			LOG_ERROR("epoll_wait出错");
			break;
		}
	}

	LOG_INFO("EventLoop停止，线程ID：" + std::to_string(m_threadId));
}



void EventLoop::stop() {
	m_running = fase;
}

void EventLoop::addFd(int fd, uint32_t events) {
	m_epoll.addFd(fd, events);
}

void EventLoop::delFd(int fd, uint32_t events) {
	m_epoll.delFd(fd, events);
}

void EventLoop::handleEvents(int n) {
	auto events = m_epoll.getEvents();
	for (int i = 0; i < n; ++i) {
		int fd = events[i].data.fd;
		uint32_t event = events[i].events;

		for (int i = 0; i < n; ++i) {
			int fd = m_epoll.getEvents()[i].data.fd;
			uint32_t events = m_epoll.getEvents()[i].events;

			if (events & (EPOLLIN | EPOLLPRI)) {
				// 读事件
				handleRead(fd);
			}
			if (events & EPOLLOUT) {
				// 写事件
				handleWrite(fd);
			}
			if (events & (EPOLLHUP | EPOLLRDHUP)) {
				// 关闭事件
				handleClose(fd);
			}
			if (events & EPOLLERR) {
				// 错误事件
				LOG_ERROR("fd " + std::to_string(fd) + " 发生错误");
				handleClose(fd);
			}
		}
	}
}

void EventLoop::handleRead(int fd) {
	updateActiveTime(fd);  // 收到数据，刷新心跳
	LOG_DEBUG("handleRead fd=%d", fd);
	if (m_isMainReactor) {
		//主Reactor处理新连接
		struct  socketaddr_in clientAddr;
		Socket listenSocket(fd);//构建用于监听的fd
		int connFd = listenSocket.accept(&clientAddr);
		if (connFd > 0) {
			LOG_INFO("新连接，客户端FD：" + std::to_string(connFd));
			//TODO：将connFd分配给子Reactor

		}
	}
	else {
		//子Reactor处理读写事件
		m_threadPool.submit([fd]() {
			//TODO:读数据，并处理业务逻辑
			char buf[1024] = { 0 };
			int n = read(fd, buf, sizeof(buf) - 1);
			if (n > 0) {
				LOG_INFO("收到数据 (fd=" + std::to_string(fd) + ")：" + std::string(buf));
				// 回显数据
				write(fd, buf, n);
			}
			else if (n == 0) {
				LOG_INFO("客户端关闭连接 (fd=" + std::to_string(fd) + ")");
				close(fd);
			}
			else {
				LOG_ERROR("读取数据失败 (fd=" + std::to_string(fd) + ")");
				close(fd);
			}
		});
	}
}

void EventLoop::handleWrite(int fd) {
	updateActiveTime(fd);  // 发送数据，刷新心跳
	LOG_DEBUG("handleWrite fd=%d", fd);
	//TODO：处理写事件
}

void EventLoop::handleClose(int fd) {
	LOG_INFO("关闭fd：" + std::to_string(fd));
	m_epoll.delFd(fd);
	close(fd);
}

// 更新活跃时间（收到数据/发送数据时调用）
void EventLoop::updateActiveTime(int fd) {
	m_active_time[fd] = std::chrono::steady_clock::now();
}

// 移除连接（清理资源）
void EventLoop::removeConnection(int fd) {
	m_epoll.del(fd);
	close(fd);
	m_active_time.erase(fd);
	LOG_INFO("Connection removed, fd=%d", fd);
}

// 心跳检测核心函数
void EventLoop::handleHeartbeat() {
	auto now = std::chrono::steady_clock::now();
	// 遍历所有连接，检查超时
	for (auto it = m_active_time.begin(); it != m_active_time.end(); ) {
		int fd = it->first;
		auto last_active = it->second;
		// 计算空闲时长
		auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - last_active).count();

		if (duration >= HEARTBEAT_TIMEOUT_SEC) {
			LOG_WARN("Heartbeat timeout, close fd=%d, idle=%ds",
				fd, (int)duration);
			it = m_active_time.erase(it);
			removeConnection(fd);
		}
		else {
			++it;
		}
	}
}