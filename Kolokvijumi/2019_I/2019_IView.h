
// 2019_IView.h : interface of the CMy2019IView class
//

#pragma once


class CMy2019IView : public CView
{
protected: // create from serialization only
	CMy2019IView() noexcept;
	DECLARE_DYNCREATE(CMy2019IView)

// Attributes
public:
	CMy2019IDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CMy2019IView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in 2019_IView.cpp
inline CMy2019IDoc* CMy2019IView::GetDocument() const
   { return reinterpret_cast<CMy2019IDoc*>(m_pDocument); }
#endif

