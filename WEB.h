
// WEB.h: PROJECT_NAME 应用程序的主头文件
//

#pragma once

#ifndef __AFXWIN_H__
	#error "在包含此文件之前包含 'pch.h' 以生成 PCH"
#endif
#include <WebView2.h>
#include <WebView2EnvironmentOptions.h>
#include "resource.h"		// 主符号


// CWEBApp:
// 有关此类的实现，请参阅 WEB.cpp
//

class CWEBApp : public CWinApp
{
public:
	CWEBApp();

// 重写
public:
	virtual BOOL InitInstance();

// 实现

	DECLARE_MESSAGE_MAP()
};

extern CWEBApp theApp;
