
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
static const int   BLUE_PIECE = 4;        // indeks (0..8) dela koji je drugacije boje
static const float BLUE_X = 107;          // konacni polozaj plavog dela
static const float BLUE_Y = 245;
static const float STEP = 10;           // pomeraj plavog dela po pritisku na taster

struct PieceInfo
{
	int   slot;       // mesto u slagalici 0..8 (red * 3 + kolona)
	float angleDeg;   // ugao rotacije u stepenima
	bool  mirrorX;    // preslikavanje po X osi
	float offX, offY; // fino podesavanje pozicije
};


static const PieceInfo PIECES[9] = {
	{ 0,  155.0f, true,   8.0f,  3.0f },   // 1.bmp
	{ 8,  -58.0f, true,  -6.0f, -5.0f },   // 2.bmp
	{ 6,  -72.0f, true,  -5.0f, -3.0f },   // 3.bmp
	{ 5,  -19.0f, true,  -3.0f, -9.0f },   // 4.bmp
	{ 3,   76.0f, true,  11.0f, -8.0f },   // 5.bmp
	{ 7, -113.0f, true,   0.0f, -8.0f },   // 6.bmp
	{ 1,  125.0f, true,  11.0f, -1.0f },   // 7.bmp
	{ 4, -161.0f, true,   5.0f,  4.0f },   // 8.bmp
	{ 2, -107.0f, true,  -4.0f,  2.0f },   // 9.bmp 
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
	m_blueX = 560.0f;   // pocetni polozaj van slagalice
	m_blueY = 250.0f;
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
	// Memorijski DC sa kompatibilnom bitmapom velicine prozora
	CDC memDC;
	memDC.CreateCompatibleDC(pDC);
	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, rc.Width(), rc.Height());
	CBitmap* pOldBmp = memDC.SelectObject(&bmp);

	memDC.FillSolidRect(&rc, RGB(255, 255, 255));
	memDC.SetGraphicsMode(GM_ADVANCED);   // obavezno za svetske transformacije

	DrawGrid(&memDC);

	// Delovi slagalice: (x, y) centra bitmape, ugao (stepeni), sx, sy, mirror x, mirror y
	DrawPuzzlePiece(&memDC, &m_img[0], 102, 392, 18, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[1], 394, 99, 273, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[2], 399, 393, 342, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[3], 404, 241, 23, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[5], 101, 106, 183, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[6], 257, 395, 60, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[7], 259, 247, 86, 1, 1, true, false);
	DrawPuzzlePiece(&memDC, &m_img[8], 243, 97, 286, 1, 1, true, false);

	// Plavi deo (pomera se strelicama) crtamo poslednji da bude iznad ostalih
	DrawPuzzlePiece(&memDC, &m_img[BLUE_PIECE], m_blueX, m_blueY, 71, 1, 1, true, false);

	// Prenos iz memorijskog DC-ja u DC prozora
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
		name.Format(_T("%d.bmp"), i + 1);

		m_img[i].Load(name);
		if (i == BLUE_PIECE)
			FilterBlue(&m_img[i]);
		else
			FilterGray(&m_img[i]);

	}
}

void CIND19546View::FilterGray(DImage* img)
{
	if (!img->isValid())
		return;

	CBitmap* bmp = img->GetBitmap();
	int size = img->Width() * img->Height() * 4;   // 32 bita po pikselu: B, G, R, A
	unsigned char* buf = new unsigned char[size];

	bmp->GetBitmapBits(size, buf);

	for (int i = 0; i < size; i += 4)
	{
		int gr = 64 + (buf[i] + buf[i + 1] + buf[i + 2]) / 3;
		if (gr > 255)
			gr = 255;
		buf[i] = buf[i + 1] = buf[i + 2] = (unsigned char)gr;
	}

	bmp->SetBitmapBits(size, buf);
	delete[] buf;
}

void CIND19546View::FilterBlue(DImage* img)
{
	if (!img->isValid())
		return;

	CBitmap* bmp = img->GetBitmap();
	int size = img->Width() * img->Height() * 4;
	unsigned char* buf = new unsigned char[size];

	bmp->GetBitmapBits(size, buf);

	for (int i = 0; i < size; i += 4)
	{
		int gr = 64 + (buf[i] + buf[i + 1] + buf[i + 2]) / 3;
		if (gr > 255)
			gr = 255;
		buf[i] = (unsigned char)gr;       // B
		buf[i + 1] = 0;                   // G
		buf[i + 2] = 0;                   // R
	}

	bmp->SetBitmapBits(size, buf);
	delete[] buf;
}

void CIND19546View::DrawPuzzlePiece(CDC* pDC, DImage* img, float x, float y, float angle, float sx, float sy, bool mx, bool my)
{
	if (!img->isValid())
		return;

	int w = img->Width();
	int h = img->Height();

	// 1. Bitmapa sa slikom dela i monohromatska bitmapa (maska)
	CBitmap bmpImage;
	bmpImage.CreateCompatibleBitmap(pDC, w, h);
	CBitmap bmpMask;
	bmpMask.CreateBitmap(w, h, 1, 1, NULL);

	CDC srcDC, maskDC;
	srcDC.CreateCompatibleDC(pDC);
	maskDC.CreateCompatibleDC(pDC);
	CBitmap* pOldSrc = srcDC.SelectObject(&bmpImage);
	CBitmap* pOldMask = maskDC.SelectObject(&bmpMask);

	img->Draw(&srcDC, CRect(0, 0, w, h), CRect(0, 0, w, h));

	// 2. Maska: boja gornjeg levog piksela je pozadina (u masci postaje 1/belo, ostalo 0/crno)
	COLORREF clrTopLeft = srcDC.GetPixel(0, 0);
	srcDC.SetBkColor(clrTopLeft);
	maskDC.BitBlt(0, 0, w, h, &srcDC, 0, 0, SRCCOPY);

	// 3. Pozadinu na slici pretvaramo u crnu (slika AND maska)
	srcDC.SetTextColor(RGB(255, 255, 255));
	srcDC.SetBkColor(RGB(0, 0, 0));
	srcDC.BitBlt(0, 0, w, h, &maskDC, 0, 0, SRCAND);

	// 4. Transformacije. Sa LEFT multiply poslednja navedena transformacija se primenjuje
	//    prva na objekat: centar bitmape u (0,0) -> mirror -> scale -> rotate -> translate u (x, y)
	XFORM oldForm;
	pDC->GetWorldTransform(&oldForm);

	Translate(pDC, x, y, false);
	Rotate(pDC, angle * PI / 180.0f, false);
	Scale(pDC, sx, sy, false);
	Mirror(pDC, mx, my, false);
	Translate(pDC, -w / 2.0f, -h / 2.0f, false);

	// 5. Prvo maska (AND) "iseca rupu", pa slika (OR) popunjava rupu
	pDC->BitBlt(0, 0, w, h, &maskDC, 0, 0, SRCAND);
	pDC->BitBlt(0, 0, w, h, &srcDC, 0, 0, SRCPAINT);

	pDC->SetWorldTransform(&oldForm);   // vracamo staru transformaciju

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
