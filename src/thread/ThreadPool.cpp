#include "thread/ThreadPool.h"

ThreadPool::ThreadPool(size_t threadNum) : m_running(true) {
	LOG_INFO("创建线程，线程数：" + std::to_string(threadNum));

	//创建工作线程
	for (int i = 0; i < threadNum; i++) {
		m_wokers.emplace_back([this]() {
			this->woker();
			});
	}
}

ThreadPool::~ThreadPool() {
	m_running.store(false);
	m_cond.notify_all();

	//等待所有线程退出
	for (auto& thread : m_workers) {
		if (thread.joinable()) {
			thread.join();
		}
	}

	LOG_INFO("线程池已停止");
}

void ThreadPool::submit(std::function<void()> task) {
	if (!m_running) {
		LOG_ERROR("线程池已停止，无法提交任务");
		return;
	}

	//队列添加一个任务并唤醒一个线程处理
	std::lock_guard<std::mutex> lock(m_mutex);
	m_tasks.push(std::move(task));
	m_cond.notify_one();
}

void worker() 
{
	LOG_INFO("工作线程启动，ID:" + std::to_string(std::this_thread::get_id()));

	while (m_running) {
		std::function<void()> task;

		//加锁任务，使用代码块减少锁的作用域
		{
			std::unique_lock<std::mutex> lock(m_mutex);
			//等待任务或停止信号
			m_cond.wait(lock, [this]() {
				return !m_running || !m_tasks.empty();
			});

			//线程池停止且任务队列为空，退出
			if (!m_running && !m_tasks.empty()) {
				break;
			}

			//取任务
			task = std::move(m_tasks.front());
			m_tasks.pop();
		}

		//执行任务
		try {
			task();
		}
		catch (const std::exception& e) {
			LOG_ERROR("任务执行异常" + std::string(e.what()));
		}
		catch (...) {
			LOG_ERROR("任务执行未知异常");
		}
	}

	LOG_INFO("工作线程退出，ID：" + std::to_string(std::this_thread::get_id()));
}