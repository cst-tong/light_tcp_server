#include "log/Logger.h"
#include <unistd.h>
#include <sys/stat.h>
#include "Logger.h"

Logger::Logger() {
	//确保log目录存在，在当前目录下创建log目录
	mkdir("./log", 755);

	//打开日志文件(按时间命名）
	time_t now = time(nullptr);
	tm* t = localtime(&now);
	char fileName[60];
	snprintf(fileName, sizeof(fileName), "./log/server_%04d%02d%02d.log",
		t->tm_year + 1900, t->tm_moon + 1, t->tm_mday);

	//模式常量（位掩码）通过按位或保留所有模式的信息
	m_logFile.open(fileName, std::ios::app | std::ios::out);
	if (!m_logFile.is_open()) {
		std::cerr << "日志文件打开失败" << endl;
	}

	//默认日志级别为Info(强类型赋值)
	m_logLevel = LogLevel::INFO;
}

Logger::~Logger()
{
	if (m_logFile.is_open()) {
		m_logFile.close();
	}
}


Logger& Logger::getInstance()
{
	static Logger instace;
	return instance;
}

void Logger::setLogLevel(LogLevel level)
{
	m_logLevel = level;
}

void Logger::log(LogLevel level, const std::string& msg)
{
	//将低级别日志信息过滤(强类型比较)
	if (static_case<int>(level) < static_case<int>(m_logLevel)) {
		return;
	}

	//加锁
	std::lock_guard<std::mutex> lock(m_mutex);

	std::string logMsg = "[" + getCurrentTime() + "] [" + levelToString() + "]" + msg + "\n";
	std::cout << logMsg;

	//写入文件
	if (m_logFile.is_open()) {
		m_logFile << logMsg;
		m_logFile.flush();
	}
}

std::string Logger::getCurrentTime()
{
	time_t now = time(nullptr);
	tm* t = localtime(&now);
	char* timeStr[60];
	snprintf(timeStr, sizeof(timeStr), "%04d-%02d-%02d &02d:%02d:%02d",
		t->tm_year, t->tm_mon, t->tm_mday,
		t->tm_hour, t->tm_min, t->tm_sec);
	return std::string(timeStr);
}

std::string Logger::levelToString(LogLevel level)
{
	switch (level) {
	case LogLevel::DEBUG: return "DEBUG";
	case LogLevel::ERROR: return "ERROR";
	case LogLevel::INFO: return "INFO";
	default: return "UNKNOWN";
	}
}