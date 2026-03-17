#ifndef EPOLL_H
#define EPOLL_H

#include <sys/epoll.h>
#include <vector>
#include <unordered_map>
#include "log/Logger.h"

//事件回调包装函数类型
using EventCallBack = std::function<void(int)>;

class Epoll {
public:
	static const int kMaxEvents = 1024;//最大事件数

	Epoll();
	~Epoll();

	//禁止拷贝
	Epoll(const Epoll&) = delete;
	Epoll& operator=() (const Epoll&) = delete;

	//添加fd到epoll
	void addFd(int fd, uint32_t events);

	//修改fd的事件
	void modFd(int fd, uint32_t events);

	//删除fd
	void delFd(int fd, uint32_t events);

	//等待事件（返回就绪事件数）
	int wait(int timeoutMs = -1);



	/*epoll 处理的事件循环是程序的核心，这些回调设置/事件获取函数会被频繁调用*/

	//获取就绪的事件数组
	struct epoll_event* getEvents() { return m_events; }

	//设置回调函数
	void setReadCallback(EventCallBack cb) { m_readCallback = std::move(cb); }
	void setWriteCallback(EventCallBack cb) { m_writeCallback = std::move(cb); }
	void setCloseCallback(EventCallBack cb) { m_closeCallback = std::move(cb); }

private:
	int m_epollFd;
	struct epoll_event m_events[kMaxEvents];	//事件数组
	EventCallBack m_readCallback;				//读回调
	EventCallBack m_writeCallback;				//写回调
	EventCallBack m_closeCallback;				//关闭回调
};

#endif 
