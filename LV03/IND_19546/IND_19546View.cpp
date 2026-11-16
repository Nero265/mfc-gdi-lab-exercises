
// IND_19546View.cpp : implementation of the CIND19546View class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "IND_19546.h"
#endif

#include "IND_19546Doc.h"
#include "IND_19546View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


const float PI = 3.14159265358979f;
// Mreza 3x3: gornji levi ugao slagalice, velicina polja, velicina slike dela
const float START_X = 25.0f;
const float START_Y = 25.0f;
const float TILE = 150.0f;
const float PIECE_SIZE = 256.0f;


struct PieceInfo
{
	int   slot;       // mesto u slagalici 0..8 (red * 3 + kolona)
	float angleDeg;   // ugao
	bool  mirrorX;
	float offX, offY; // fino podesavanje
};

static const PieceInfo PIECES[9] = {
	{ 0,  155.0f, true,   8.0f,  3.0f },   // p1
	{ 4,  -58.0f, true,  -6.0f, -5.0f },   // p2 (lice)
	{ 5,  -72.0f, true,  -5.0f, -3.0f },   // p3
	{ 6,  -19.0f, true,  -3.0f, -9.0f },   // p4
	{ 2,   76.0f, true,  11.0f, -8.0f },   // p5
	{ 7, -113.0f, true,   0.0f, -8.0f },   // p6 (plavi)
	{ 1,  125.0f, true,  11.0f, -1.0f },   // p7
	{ 8, -161.0f, true,   5.0f,  4.0f },   // p8
	{ 3, -107.0f, true,  -4.0f,  2.0f },   // p9
};

// CIND19546View

IMPLEMENT_DYNCREATE(CIND19546View, CView)

BEGIN_MESSAGE_MAP(CIND19546View, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
//	ON_WM_CHAR()
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CIND19546View construction/destruction

CIND19546View::CIND19546View() noexcept
{
	// TODO: add construction code here
	m_blueX = 600.0f;   // pocetni polozaj van slagalice
	m_blueY = 400.0f;
	LoadImages();

}

CIND19546View::~CIND19546View()
{
}

BOOL CIND19546View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CIND19546View drawing

void CIND19546View::DrawGrid(CDC* pDC)
{
	CPen pen(PS_SOLID, 1, RGB(220, 220, 220));
	CPen* pOldPen = pDC->SelectObject(&pen);

	for (int x = 0; x <= 500; x += 25)
	{
		pDC->MoveTo(x, 0);
		pDC->LineTo(x, 500);
	}
	for (int y = 0; y <= 500; y += 25)
	{
		pDC->MoveTo(0, y);
		pDC->LineTo(500, y);
	}

	pDC->SelectObject(pOldPen);
}

void CIND19546View::OnDraw(CDC* pDC)
{
	CIND19546Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	CRect rc;
	GetClientRect(&rc);
	if (rc.Width() <= 0 || rc.Height() <= 0)
		return;

	// TODO: add draw code for native data here
	// sve se crta u memorijski DC
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, rc.Width(), rc.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&bmp);

	memDC.FillSolidRect(rc, RGB(255, 255, 255));
	memDC.SetGraphicsMode(GM_ADVANCED);

	DrawGrid(&memDC);

	for (int i = 0; i < PIECE_COUNT; i++)
	{
		if (!m_img[i].isValid())
			continue;

		const PieceInfo& pi = PIECES[i];
		float x, y;

		if (i == BLUE_PIECE)
		{
			x = m_blueX;
			y = m_blueY;
		}
		else
		{
			x = START_X + (pi.slot % 3 + 0.5f) * TILE;
			y = START_Y + (pi.slot / 3 + 0.5f) * TILE;
		}

		float s = PIECE_SIZE / m_img[i].Width();

		DrawPuzzlePiece(&memDC, &m_img[i],
			x + pi.offX, y + pi.offY,
			pi.angleDeg * PI / 180.0f,
			s, s, pi.mirrorX, false);
	}

	// jedan prenos na ekran
	pDC->BitBlt(0, 0, rc.Width(), rc.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(pOldBmp);
}

void CIND19546View::Translate(CDC* pDC, float dX, float dY, bool rightMultiply)
{
	XFORM xf = { 1,0,0,1,dX, dY };
	pDC->ModifyWorldTransform(&xf, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CIND19546View::Scale(CDC* pDC, float sX, float sY, bool rightMultiply)
{
	XFORM xf = { sX, 0, 0, sY, 0, 0 };
	pDC->ModifyWorldTransform(&xf, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CIND19546View::Rotate(CDC* pDC, float angle, bool rightMultiply)
{
	XFORM xf = { cosf(angle), sinf(angle), -sinf(angle), cosf(angle), 0, 0};
	pDC->ModifyWorldTransform(&xf, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CIND19546View::Mirror(CDC* pDC, bool mx, bool my, bool rightMultiply)
{
	XFORM xf = { mx ? -1.0f : 1.0f, 0, 0, my ? -1.0f : 1.0f, 0, 0 };
	pDC->ModifyWorldTransform(&xf, rightMultiply ? MWT_RIGHTMULTIPLY : MWT_LEFTMULTIPLY);
}

void CIND19546View::LoadImages()
{
	for (int i = 0; i < PIECE_COUNT; i++)
	{
		CString name;
		name.Format(_T("p%d.bmp"), i + 1);

		if (m_img[i].Load(name))
			FilterPiece(&m_img[i], i == BLUE_PIECE);
	}
}

void CIND19546View::FilterPiece(DImage* img, bool blue)
{
	unsigned char* p = img->GetDIBBits();
	int bpp = img->BPP();
	if (!p || bpp < 3)
		return;

	int n = img->Width() * img->Height();
	unsigned char kb = p[0], kg = p[1], kr = p[2];

	for (int i = 0; i < n; i++)
	{
		unsigned char* px = p + i * bpp;
		int b = px[0], g = px[1], r = px[2];

		// pozadina, ili piksel na ivici koji je pomesan sa zelenom
		bool isKey = (b == kb && g == kg && r == kr);
		bool greenish = (g > 120) && (g - max(r, b) > 35);

		if (isKey || greenish)
		{
			px[0] = kb; px[1] = kg; px[2] = kr;   // postaje tacna boja pozadine
			continue;
		}

		int gr = 64 + (b + g + r) / 3;
		if (gr > 255) gr = 255;

		if (blue)
		{
			px[0] = (unsigned char)gr;
			px[1] = 0;
			px[2] = 0;
		}
		else
		{
			px[0] = px[1] = px[2] = (unsigned char)gr;
		}
	}

	img->Update();
}

void CIND19546View::DrawPuzzlePiece(CDC* pDC, DImage* img, float x, float y,
	float angle, float sx, float sy, bool mx, bool my)
{
	int w = img->Width();
	int h = img->Height();

	CDC srcDC, maskDC;
	srcDC.CreateCompatibleDC(pDC);
	maskDC.CreateCompatibleDC(pDC);

	CBitmap bmpImage, bmpMask;
	bmpImage.CreateCompatibleBitmap(pDC, w, h);
	bmpMask.CreateBitmap(w, h, 1, 1, NULL);

	CBitmap* pOldSrc = srcDC.SelectObject(&bmpImage);
	CBitmap* pOldMask = maskDC.SelectObject(&bmpMask);

	img->Draw(&srcDC, CRect(0, 0, w, h), CRect(0, 0, w, h));

	// monohromatska maska: pozadina = belo, deo slagalice = crno
	COLORREF clrTopLeft = srcDC.GetPixel(0, 0);
	COLORREF clrSaveBk = srcDC.SetBkColor(clrTopLeft);
	maskDC.BitBlt(0, 0, w, h, &srcDC, 0, 0, SRCCOPY);

	// pozadina u izvornoj slici postaje crna
	COLORREF clrSaveText = srcDC.SetTextColor(RGB(255, 255, 255));
	srcDC.SetBkColor(RGB(0, 0, 0));
	srcDC.BitBlt(0, 0, w, h, &maskDC, 0, 0, SRCAND);
	srcDC.SetTextColor(clrSaveText);
	srcDC.SetBkColor(clrSaveBk);

	// svetske transformacije (redom kojim su napisane)
	pDC->SetGraphicsMode(GM_ADVANCED);

	XFORM xfOld;
	pDC->GetWorldTransform(&xfOld);

	Translate(pDC, -w / 2.0f, -h / 2.0f, true);
	Scale(pDC, sx, sy, true);
	Mirror(pDC, mx, my, true);
	Rotate(pDC, angle, true);
	Translate(pDC, x, y, true);

	// transparentan prikaz: maska AND, pa slika OR
	pDC->SetTextColor(RGB(0, 0, 0));
	pDC->SetBkColor(RGB(255, 255, 255));

	pDC->BitBlt(0, 0, w, h, &maskDC, 0, 0, SRCAND);
	pDC->BitBlt(0, 0, w, h, &srcDC, 0, 0, SRCPAINT);

	pDC->SetWorldTransform(&xfOld);

	srcDC.SelectObject(pOldSrc);
	maskDC.SelectObject(pOldMask);
}


// CIND19546View printing

BOOL CIND19546View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CIND19546View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CIND19546View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CIND19546View diagnostics

#ifdef _DEBUG
void CIND19546View::AssertValid() const
{
	CView::AssertValid();
}

void CIND19546View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CIND19546Doc* CIND19546View::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CIND19546Doc)));
	return (CIND19546Doc*)m_pDocument;
}
#endif //_DEBUG


// CIND19546View message handlers

BOOL CIND19546View::OnEraseBkgnd(CDC* pDC)
{
	// TODO: Add your message handler code here and/or call default

	return TRUE;
}

void CIND19546View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default

	const float STEP = 5.0f;
	bool changed = true;

	switch (nChar)
	{
	case VK_LEFT:  m_blueX -= STEP; break;
	case VK_RIGHT: m_blueX += STEP; break;
	case VK_UP:    m_blueY -= STEP; break;
	case VK_DOWN:  m_blueY += STEP; break;
	default:       changed = false; break;
	}

	if (changed)
		Invalidate(FALSE);

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
