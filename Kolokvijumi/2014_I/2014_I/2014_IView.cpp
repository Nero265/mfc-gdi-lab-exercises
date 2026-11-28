
// 2014_IView.cpp : implementation of the CMy2014IView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "2014_I.h"
#endif

#define toRad (3.1415926535 / 180.0)
#define toDeg (180.0 / 3.1415926535)

#include "2014_IDoc.h"
#include "2014_IView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMy2014IView

IMPLEMENT_DYNCREATE(CMy2014IView, CView)

BEGIN_MESSAGE_MAP(CMy2014IView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

// CMy2014IView construction/destruction

CMy2014IView::CMy2014IView() noexcept
{
	// TODO: add construction code here
	m_angle = 10.0f;
	m_hPos = 0;
	m_pWheel = new DImage();
	m_pWheel->Load(CString("Wheel.png"));
	m_met = GetEnhMetaFile(CString("clio.emf"));
}

CMy2014IView::~CMy2014IView()
{
	delete m_pWheel;
	DeleteEnhMetaFile(m_met);
}

BOOL CMy2014IView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CMy2014IView drawing

void CMy2014IView::OnDraw(CDC* pDC)
{
	CMy2014IDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	CRect rect;
	GetClientRect(&rect);

	CDC* pMemDC = new CDC();
	pMemDC->CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
	pMemDC->SelectObject(&bmp);
	CBrush brush(RGB(200, 220, 255));
	CBrush* pOldBrush = pMemDC->SelectObject(&brush);
	pMemDC->Rectangle(0, 0, rect.Width(), rect.Height());
	pMemDC->SelectObject(pOldBrush);

	XFORM tOld;
	int gm = pMemDC->SetGraphicsMode(GM_ADVANCED);
	pMemDC->GetWorldTransform(&tOld);
	float angle = m_angle;
	DrawGround(pMemDC, angle);

	int carWidth = 450;
	int carHeight = carWidth / 2.5;
	int x = 0 + m_hPos, y = 0, r = 38;
	float alpha = toDeg * m_hPos / (2 * 3.141592653589793238);

	pMemDC->GetWorldTransform(&tOld);

	Translate(pMemDC, carWidth / 2.0, -carHeight / 2.0 - r / 2.0, true);
	Rotate(pMemDC, -angle, true);
	Translate(pMemDC, 0.0, rect.Height(), true);

	DrawCar(pMemDC, x, y, carWidth, carWidth / 2.5, 0.0f); // Kola
	DrawWheel(pMemDC, x - 155, y + 70, r, alpha); // tockovi
	DrawWheel(pMemDC, x + 135, y + 70, r, alpha);
	pMemDC->SetWorldTransform(&tOld);
	pMemDC->SetGraphicsMode(gm);
	pDC->BitBlt(0, 0, rect.Width(), rect.Height(), pMemDC, 0, 0, SRCCOPY);
	pMemDC->DeleteDC();
	delete pMemDC;
}

void CMy2014IView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM trans;
	trans.eM11 = 1.0;
	trans.eM12 = 0.0;
	trans.eM21 = 0.0;
	trans.eM22 = 1.0;
	trans.eDx = dX;
	trans.eDy = dY;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&trans, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&trans, MWT_LEFTMULTIPLY);
}

void CMy2014IView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	XFORM trans;
	trans.eM11 = cos(angle*toRad);
	trans.eM12 = sin(angle * toRad);
	trans.eM21 = -sin(angle*toRad);
	trans.eM22 = cos(angle*toRad);
	trans.eDx =0;
	trans.eDy = 0;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&trans, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&trans, MWT_LEFTMULTIPLY);
}

void CMy2014IView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM trans;
	trans.eM11 = sX;
	trans.eM12 = 0.0;
	trans.eM21 = 0.0;
	trans.eM22 = sY;
	trans.eDx = 0;
	trans.eDy = 0;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&trans, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&trans, MWT_LEFTMULTIPLY);
}

void CMy2014IView::DrawGround(CDC* pDC, float angle) {
	CRect rect;
	GetClientRect(&rect);

	CPen pen(PS_SOLID, 3, RGB(128, 32, 32));
	CPen* pOldPen = pDC->SelectObject(&pen);

	CBrush brush(HS_FDIAGONAL, RGB(128, 32, 32));
	CBrush* pOldBrush = pDC->SelectObject(&brush);

	POINT pts[3];
	pts[0].x = rect.left; pts[0].y = rect.bottom;
	pts[1].x = rect.right; pts[1].y = rect.bottom;
	pts[2].x = rect.right; pts[2].y = rect.bottom - rect.Width() * tan(angle * toRad);
	COLORREF oldBkColor = pDC->SetBkColor(RGB(220, 255, 192));
	pDC->Polygon(pts, 3);
	pDC->SetBkColor(oldBkColor);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}

void CMy2014IView::DrawCar(CDC* pDC, int x, int y, int w, int h, float angle)
{
	pDC->PlayMetaFile(m_met, CRect(x + w / 2, y - h / 2, x - w / 2, y + h / 2));
}

void CMy2014IView::DrawWheel(CDC* pDC, int x, int y, int r, float angle)
{
	XFORM transOld;
	pDC->GetWorldTransform(&transOld);
	Translate(pDC, x, y, false);
	Rotate(pDC, angle, false);

	int dx = 52, dy = 15, w = 376;
	CRect srcRc(dx, dy, dx + w, dy + w);
	CRect dstRc(-r, -r, r, r);
	m_pWheel->DrawTransparent(pDC, srcRc, dstRc);
	pDC->SetWorldTransform(&transOld);
}



// CMy2014IView printing

BOOL CMy2014IView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CMy2014IView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CMy2014IView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CMy2014IView diagnostics

#ifdef _DEBUG
void CMy2014IView::AssertValid() const
{
	CView::AssertValid();
}

void CMy2014IView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMy2014IDoc* CMy2014IView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMy2014IDoc)));
	return (CMy2014IDoc*)m_pDocument;
}
#endif //_DEBUG


// CMy2014IView message handlers

void CMy2014IView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if (nChar == VK_RIGHT)
	{
		m_hPos += 10.0;
		Invalidate();
	}
	if (nChar == VK_LEFT)
	{
		m_hPos -= 10.0;
		if (m_hPos < 0.0)
			m_hPos = 0.0;
		Invalidate();
	}
	if (nChar == VK_UP)
	{
		m_hPos = 0.0;
		m_angle += 10.0f;
		if (m_angle > 80.0f)
			m_angle = 80.0f;
		Invalidate();
	}
	if (nChar == VK_DOWN)
	{
		m_hPos = 0.0;
		m_angle -= 10.0f;
		if (m_angle < -10.0f)
			m_angle = -10.0f;
		Invalidate();
	}
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

BOOL CMy2014IView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}