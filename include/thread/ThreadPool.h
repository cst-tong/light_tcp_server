#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <vector>
#include <thread>
#include <mutex>
#include <queue>
#include <functional>
#include <condition_variable>
#include <atomic>
#include "log/Logger.h"

class ThreadPool {
public:
	explict ThreadPool(size_t threadNum = 4);//explict关键字避免参数隐式转换

	~ThreadPool();

	//提交线程任务
	void submit(std::function<void()> task);//std::function<void>函数包装器，表示任何符合 “无参数、无返回值” 特征的可调用对象

private:
	//线程工作函数
	void worker();

	std::vector<std::thread> m_workders;//工作线程列表
	std::queue<std::function<void()> > m_tasks;//任务队列

	std::mutex m_mutex;//队列互斥锁
	std::atomic<bool> m_running;//线程池运行状态
	std::condition_variable m_cond//条件变量
};

#endif