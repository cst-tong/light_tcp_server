#ifndef EVENT_LOOP_H
#define EVENT_LOOP_h

#include <atomic>
#include <thread>
#include "net/Epoll.h"
#include "thread/ThreadPool.h"

class EventLoop {
public:

	EventLoop();
	~EventLoop();

	EventLoop(const EventLoop&) = delete;
	EventLoop& operator=(const EventLoop&) = delete;

	//启动事件循环
	void loop();

	//停止事件循环
	void stop();

	//添加文件描述符
	void addFd(int fd, uint32_t events);

	//删除文件描述符
	void delFd(int fd, uint32_t events);

	//获取线程池
	ThreadPool& getThreadPool() { return m_threadPool; }

	//设置住Reactor标志
	void setMainReactor(bool isMain) { m_isMainReactor = isMain; }

private:
	//处理就绪事件
	void handleEvents(int n);

	//处理读事件
	void handleRead(int fd);

	//处理写事件
	void handleWrite(int fd);

	//处理关闭事件
	void handleClose(int fd);

	Epoll m_epoll;	//Epoll实例
	std::atomic<bool> m_running;	//循环运行状态
	std::thread::id m_threadId;		//所属线程ID
	ThreadPool m_threadPool;		//线程池
	bool m_isMainReactor;			//是否为主Reactor

	
	void handleHeartbeat();		//心跳检测
	void updateActiveTime();	//更新活跃事件
	void removeConnection();	//移除连接

	using TimePoint = std::chrono::steady_clock::time_point;
	std::unordered_map<int, TimePoint> m_active_time;  // 记录每个fd最后活跃时间
	static const int HEARTBEAT_TIMEOUT_SEC = 10;        // 10秒无活动则断开
};

#endif