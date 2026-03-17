#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <ctime>

//日志级别
enum class LogLevel{
	DEBUG,
	INFO,
	ERROR
};

class Logger {
public:
	//单例模式
	static Logger& getInstance();

	//设置日志级别
	void setLogLevel(LogLevel level);

	//输出日志
	void log(LogLevel level, const std::string& msg);

private:
	Logger();
	~Logger();
	Logger(const Logger&) = delete;//显式删除 Logger 类的拷贝构造函数
	Logger& operator=(const Logger&) = delete;

	//获取当前时间
	std::string getCurrentTime();

	//日志级别转字符串
	std::string levelToString(LogLevel level);

	LogLevel m_logLevel;//当前日志级别
	std::ofstream m_logFile;//日志流
	std::mutex m_mutex;//日志写入锁

};

//日志宏
#define LOG_DEBUG(msg) Logger::getInstance().log(LoggerLevel::DEBUG, msg);
#define LOG_INFO(msg) Logger::getInstance().log(LoggerLevel::INFO, msg);
#define LOG_ERROR(msg) Logger::getInstance().log(LoggerLevel::ERROR, msg);

#endif