#pragma once
#include "pch.h"

class AsyncJob
{
public:
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(AsyncJob);
};

class AJStateChanger : public AsyncJob
{
public:
	int nStartTime; //0x04
	//...
};

class CAsyncJobMgr
{
public:
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(CAsyncJobMgr);
public:
	void StartJob(AsyncJob* pJob);
	void StopJob(AsyncJob* pJob, int a2, int nJobID_1, int nJobID_2);
};