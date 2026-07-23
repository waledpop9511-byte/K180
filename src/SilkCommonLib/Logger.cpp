#include "pch.h"
#include "Logger.h"

const char* arrLogLevelText[] =
{
	"Normal",
	"Warning",
	"Error",
	"Fatal"
};

void CLogger::WriteLogA(int nLogLevel, const char* szMsg, ...)
{
	va_list lstVA;
	va_start(lstVA, szMsg);

	char szBuffer[LOG_MSG_BUF_LEN] = { 0 };
	vsprintf(szBuffer, szMsg, lstVA);


	//Build up time str
	time_t now = time(0);
	char* szSysTime = strtok(ctime(&now), "\n");

	char szTmpBuffer[LOG_MSG_BUF_LEN] = { 0 };
	sprintf(szTmpBuffer, "[%s, \t%s]\t -> %s\n", arrLogLevelText[nLogLevel], szSysTime, szBuffer);

	//Output
	printf(szTmpBuffer);

	va_end(lstVA);
}
