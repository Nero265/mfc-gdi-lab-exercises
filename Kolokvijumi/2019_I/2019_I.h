
// 2019_I.h : main header file for the 2019_I application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CMy2019IApp:
// See 2019_I.cpp for the implementation of this class
//

class CMy2019IApp : public CWinApp
{
public:
	CMy2019IApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CMy2019IApp theApp;
