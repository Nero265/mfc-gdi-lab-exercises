
// 2014_I.h : main header file for the 2014_I application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CMy2014IApp:
// See 2014_I.cpp for the implementation of this class
//

class CMy2014IApp : public CWinApp
{
public:
	CMy2014IApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CMy2014IApp theApp;
