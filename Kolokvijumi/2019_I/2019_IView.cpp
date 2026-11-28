
// 2019_IView.cpp : implementation of the CMy2019IView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "2019_I.h"
#endif

#include "2019_IDoc.h"
#include "2019_IView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMy2019IView

IMPLEMENT_DYNCREATE(CMy2019IView, CView)

BEGIN_MESSAGE_MAP(CMy2019IView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
END_MESSAGE_MAP()

// CMy2019IView construction/destruction

CMy2019IView::CMy2019IView() noexcept
{
	// TODO: add construction code here

}

CMy2019IView::~CMy2019IView()
{
}

BOOL CMy2019IView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CMy2019IView drawing

void CMy2019IView::OnDraw(CDC* /*pDC*/)
{
	CMy2019IDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
}


// CMy2019IView printing

BOOL CMy2019IView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CMy2019IView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CMy2019IView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CMy2019IView diagnostics

#ifdef _DEBUG
void CMy2019IView::AssertValid() const
{
	CView::AssertValid();
}

void CMy2019IView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMy2019IDoc* CMy2019IView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMy2019IDoc)));
	return (CMy2019IDoc*)m_pDocument;
}
#endif //_DEBUG


// CMy2019IView message handlers
