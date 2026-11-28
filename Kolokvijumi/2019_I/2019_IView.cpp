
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

#define toRad(deg) ((deg) * (3.14159265358979323846 / 180.0))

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
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CMy2019IView construction/destruction

CMy2019IView::CMy2019IView() noexcept
{
	// TODO: add construction code here
	m_alphaA1 = 0;

	m_pArm1 = new DImage();
	m_pArm1->Load(CString("arm1.png"));

	m_pArm2 = new DImage();
	m_pArm2->Load(CString("arm2.png"));

	m_pLeg1 = new DImage();
	m_pLeg1->Load(CString("leg1.png"));

	m_pLeg2 = new DImage();
	m_pLeg2->Load(CString("leg2.png"));

	m_pBody = new DImage();
	m_pBody->Load(CString("body1.png"));

	m_pBackground = new DImage();
	m_pBackground->Load(CString("background.jpg"));

	m_alphaA1 = 0;
	m_alphaA2 = 0;
	m_alphaL1 = 0;
	m_alphaL2 = 0;
	m_alphaB1 = 0;
}

CMy2019IView::~CMy2019IView()
{
	delete m_pArm1;
	delete m_pArm2;
	delete m_pLeg1;
	delete m_pLeg2;
	delete m_pBackground;
	delete m_pBody;
}

BOOL CMy2019IView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CMy2019IView drawing

void CMy2019IView::OnDraw(CDC* pDC)
{
	CMy2019IDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here
	int oldMode = pDC->SetGraphicsMode(GM_ADVANCED);

	CRect rc;
	GetClientRect(&rc);
	DrawBackground(pDC, rc);
	DrawTransformers(pDC);

	pDC->SetGraphicsMode(oldMode);
}

void CMy2019IView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM trans;
	trans.eDx = dX;
	trans.eDy = dY;
	trans.eM11 = 1.0;
	trans.eM12 = 0.0;
	trans.eM21 = 0.0;
	trans.eM22 = 1.0;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&trans, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&trans, MWT_LEFTMULTIPLY);
}

void CMy2019IView::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	XFORM trans;
	float rad = toRad(angle);
	trans.eDx = 0;
	trans.eDy = 0;
	trans.eM11 = cos(rad);
	trans.eM12 = sin(rad);
	trans.eM21 = -sin(rad);
	trans.eM22 = cos(rad);
	if (rightMultiply)
		pDC->ModifyWorldTransform(&trans, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&trans, MWT_LEFTMULTIPLY);
}

void CMy2019IView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM trans;
	trans.eDx = 0;
	trans.eDy = 0;
	trans.eM11 = sX;
	trans.eM12 = 0.0;
	trans.eM21 = 0.0;
	trans.eM22 = sY;
	if (rightMultiply)
		pDC->ModifyWorldTransform(&trans, MWT_RIGHTMULTIPLY);
	else
		pDC->ModifyWorldTransform(&trans, MWT_LEFTMULTIPLY);
}

void CMy2019IView::DrawImgTransparent(CDC* pDC, DImage* pImage)
{
	int w = pImage->Width();
	int h = pImage->Height();
	CRect rect(0, 0, w, h);

	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, w, h);
	CBitmap* pOldBmp = memDC.SelectObject(&bmp);

	pImage->Draw(&memDC, rect, rect);

	COLORREF transparentColor = memDC.GetPixel(0, 0);

	pDC->TransparentBlt(0, 0, w, h, &memDC, 0, 0, w, h, transparentColor);

	memDC.SelectObject(pOldBmp);

	//unsigned char* bits = pImage->GetDIBBits();
	//COLORREF transparentColor = RGB(bits[2], bits[1], bits[0]); //BGR format
}

void CMy2019IView::DrawArm1(CDC* pDC)
{
	Translate(pDC, 34, 31, false);
	Rotate(pDC, -m_alphaA1, false);
	Translate(pDC, -34, -31, false);
	DrawImgTransparent(pDC, m_pArm1);
}

void CMy2019IView::DrawArm2(CDC* pDC)
{
	XFORM xform;
	pDC->GetWorldTransform(&xform);

	Translate(pDC, 178, 54, false);
	Translate(pDC, 34, 31, false);
	Rotate(pDC, -m_alphaA1, false);
	Translate(pDC, -34, -31, false);
	Translate(pDC, 187, 41, false);

	Translate(pDC, 23, 61, false);
	Rotate(pDC, 180 - m_alphaA2, false);
	Translate(pDC, -23, -61, false);

	DrawImgTransparent(pDC, m_pArm2);
	pDC->SetWorldTransform(&xform);
}

void CMy2019IView::DrawLeg1(CDC* pDC)
{
	Translate(pDC, 30, 125, false);
	Rotate(pDC, -m_alphaL1, false);
	Translate(pDC, -30, -125, false);
	DrawImgTransparent(pDC, m_pLeg1);
}

void CMy2019IView::DrawLeg2(CDC* pDC)
{
	XFORM xform;
	pDC->GetWorldTransform(&xform);
	Translate(pDC, 35, 60, false);
	Rotate(pDC, m_alphaL2, false);
	Translate(pDC, -35, -60, false);
	DrawImgTransparent(pDC, m_pLeg2);
	pDC->SetWorldTransform(&xform);
}

void CMy2019IView::DrawBody1(CDC* pDC)
{
	Translate(pDC, 26, 133, false);
	Rotate(pDC, -m_alphaB1, false);
	Translate(pDC, -26, -133, false);
	DrawImgTransparent(pDC, m_pBody);
}

void CMy2019IView::DrawTransformers(CDC* pDC)
{
	Translate(pDC, 200, 500, false);
	DrawLeg2(pDC);

	Translate(pDC, 5, -65, false);
	DrawLeg1(pDC);

	Translate(pDC, 212, -7, false);
	DrawBody1(pDC);
	DrawArm2(pDC);

	Translate(pDC, 178, 54, false);
	DrawArm1(pDC);
}

void CMy2019IView::DrawBackground(CDC* pDC, CRect rc)
{
	int w = m_pBackground->Width();
	int h = m_pBackground->Height();
	CRect src(0, 0, w, h);
	CRect dst(rc.left, rc.top, rc.left + w, rc.top + h); // prirodna veličina, uz gornju levu ivicu
	m_pBackground->Draw(pDC, src, dst);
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

void CMy2019IView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	if(nChar == VK_LEFT)
	{
		m_alphaA1 += 15;
		if (m_alphaA1 > 270) m_alphaA1 = 270;
		m_alphaB1 -= 1;
		if (m_alphaB1 < -20) m_alphaB1 = -20;
		m_alphaL1 += 5;
		if (m_alphaL1 > 110) m_alphaL1 = 110;
		m_alphaL2 += 5;
		if (m_alphaL2 > 110) m_alphaL2 = 110;
		m_alphaA2 += 15;
		if (m_alphaA2 > 270) m_alphaA2 = 270;
	}
	else if (nChar == VK_RIGHT)
	{
		m_alphaA1 -= 15;
		if (m_alphaA1 < 0) m_alphaA1 = 0;
		m_alphaB1 += 1;
		if (m_alphaB1 > 0) m_alphaB1 = 0;
		m_alphaL1 -= 5;
		if (m_alphaL1 < 0) m_alphaL1 = 0;
		m_alphaL2 -= 5;
		if (m_alphaL2 < 0) m_alphaL2 = 0;
		m_alphaA2 -= 15;
		if (m_alphaA2 < 0) m_alphaA2 = 0;
	}
	else if (nChar == 'Q')
	{
		m_alphaA1 += 5;
		if (m_alphaA1 > 270) m_alphaA1 = 270;
	}
	else if (nChar == 'A')
	{
		m_alphaA1 -= 5;
		if (m_alphaA1 < 0) m_alphaA1 = 0;
	}
	else if (nChar == 'T')
	{
		m_alphaA2 += 10;
		if (m_alphaA2 > 270) m_alphaA2 = 270;
	}
	else if (nChar == 'G')
	{
		m_alphaA2 -= 10;
		if (m_alphaA2 < 0) m_alphaA2 = 0;
	}
	else if (nChar == 'E')
	{
		m_alphaL1 += 5;
		if (m_alphaL1 > 110) m_alphaL1 = 110;
	}
	else if (nChar == 'D')
	{
		m_alphaL1 -= 5;
		if (m_alphaL1 < 0) m_alphaL1 = 0;
	}
	else if (nChar == 'R')
	{
		m_alphaL2 += 5;
		if (m_alphaL2 > 110) m_alphaL2 = 110;
	}
	else if (nChar == 'F')
	{
		m_alphaL2 -= 5;
		if (m_alphaL2 < 0) m_alphaL2 = 0;
	}
	else if (nChar == 'W')
	{
		m_alphaB1 += 5;
		if (m_alphaB1 > 90) m_alphaB1 = 90;
	}
	else if (nChar == 'S')
	{
		m_alphaB1 -= 5;
		if (m_alphaB1 < -20) m_alphaB1 = -20;
	}
	Invalidate();
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
