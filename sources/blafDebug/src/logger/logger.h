// (logger\logger.h) This file is part of BLAF Debug module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFDEBUG_LOGGER_LOGGER_H
#define BLAFDEBUG_LOGGER_LOGGER_H

#include "logLevels.h"

namespace BLAF
{
	/**	@brief Logger class.
	*
	*	This class is responsible for logging.
	*	Supports logging to the console and to a separate log file.
	*	In Debug configuration, logging to both the console and the file is enabled.
	*	In Release configuration, logging is enabled only to the file (which must be
	*	specified when launching the application).
	*/
	class Logger
	{
	public:
#ifdef _DEBUG
		/** @brief Constructor of class. 
		*	
		*	Initializes logger and log file (if log file was specified).
		*	
		*	@param logFile - path and name of log file.
		*/
		Logger(const std::string& logFile = "log.txt");
#else
		/** @brief Constructor of class.
		*
		*	Initializes logger and log file (if log file was specified).
		*
		*	@param logFile - path and name of log file.
		*/
		Logger(const std::string& logFile);
#endif

		/** @brief Destructor of class. */
		~Logger();

		/** @brief Log message.
		* 
		*	This method logs to the console and to log file (if log file was specified).
		*	
		*	@param level - Level of logging.
		*	@param message - Message to log.
		*	@param logToFile - Write message to log file.
		*/
		void Log(LogLevel level, const std::string& message, bool logToFile = true);

	private:
		Logger(const Logger&) = delete;
		Logger& operator=(const Logger&) = delete;

		/** @brief Print message to console.
		* 
		*	@param level - Level of logging.
		*	@param message - Message to log.
		*/
		void WriteToConsole(LogLevel level, const std::string& message);

		/** @brief Print message to log file.
		* 
		*	@param level - Level of logging.
		*	@param message - Message to log.
		*/
		void WriteToFile(LogLevel level, const std::string& message);

		/** @brief Set console text color.
		* 
		*	Using this in log message chain.
		*	
		*	@param color - Color of log message based on log level.
		*	
		*	@return ANSI color code.
		*/
		const char* SetColor(LogLevel color);

		// |LEVEL    |COLOR          |ANSI      |
		// |---------|---------------|----------|
		// | Log	 | White		 |"\033[37m"|
		// | Info	 | Light blue	 |"\033[94m"|
		// | Warning | Yellow		 |"\033[33m"|
		// | Error	 | Red			 |"\033[31m"|
		// | Fatal	 | Bright red	 |"\033[91m"|


		/** @brief Log file. */
		void* mFile = nullptr;

	};

	/**
	*	@name Logger shortcuts
	*	@{
	*/

	/** Log message with level: Log (Logger shortcut). */
	void Log_LOG(const std::string& message, bool logToFile = true);

	/** Log message with level: Info (Logger shortcut). */
	void Log_INFO(const std::string& message, bool logToFile = true);

	/** Log message with level: Warning (Logger shortcut). */
	void Log_WARNING(const std::string& message, bool logToFile = true);

	/** Log message with level: Error (Logger shortcut). */
	void Log_ERROR(const std::string& message, bool logToFile = true);

	/** Log message with level: Fatal (Logger shortcut). */
	void Log_FATAL(const std::string& message, bool logToFile = true);

	/** @} */

}

#endif