// TestView.cpp: CTestView 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "Test.h"
#endif

#include "TestDoc.h"
#include "TestView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CTestView

IMPLEMENT_DYNCREATE(CTestView, CView)

BEGIN_MESSAGE_MAP(CTestView, CView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_COMMAND(ID_GRAPH_ANIMATION, &CTestView::OnGraphAnimation)
	ON_UPDATE_COMMAND_UI(ID_GRAPH_ANIMATION, &CTestView::OnUpdateGraphAnimation)
	ON_WM_TIMER()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CTestView 构造/析构

CTestView::CTestView() noexcept
{

	// TODO: 在此处添加构造代码
	bPlay = FALSE;
	double nScaler = 70;//放大倍数
	CP2 P2[4], P, P1[4];//二维控制点
	float t = -2;

	P1[3] = CP2(1.0, 6.5 + t);//CP2(54，247);4个二维点模拟花瓶轮廓
	P1[2] = CP2(0.300, 5.9 + t);//CP2(305，246)
	P1[1] = CP2(0.320, 5.2 + t);//CP2(197，-103)
	P1[0] = CP2(1.53, 3.6 + t);//CP2(113，-183)

	CP3 PointHead[4];//三维控制点
	PointHead[0] = CP3(P1[0].x, P1[0].y, 0.0);
	PointHead[1] = CP3(P1[1].x, P1[1].y, 0.0);
	PointHead[2] = CP3(P1[2].x, P1[2].y, 0.0);
	PointHead[3] = CP3(P1[3].x, P1[3].y, 0.0);
	revoHead.ReadCubicBezierControlPoint(PointHead);
	tranHead.SetMatrix(revoHead.GetVertexArrayName(), 48);
	tranHead.Scale(nScaler, nScaler, nScaler);



	P2[3] = CP2(1.53, 3.6 + t);//CP2(54，247);4个二维点模拟花瓶轮廓
	P2[2] = CP2(2.4, 2.5 + t);//CP2(305，246)
	P2[1] = CP2(2.7, 0.6 + t);//CP2(197，-103)
	P2[0] = CP2(1.4, 0.0 + t);//CP2(113，-183)
	CP3 PointBody3[4];//三维控制点
	PointBody3[0] = CP3(P2[0].x, P2[0].y, 0.0);
	PointBody3[1] = CP3(P2[1].x, P2[1].y, 0.0);
	PointBody3[2] = CP3(P2[2].x, P2[2].y, 0.0);
	PointBody3[3] = CP3(P2[3].x, P2[3].y, 0.0);
	revoBody.ReadCubicBezierControlPoint(PointBody3);
	tranBody.SetMatrix(revoBody.GetVertexArrayName(), 48);
	tranBody.Scale(nScaler, nScaler, nScaler);


	CP3 PointBody4[4];
	PointBody4[0] = CP3(1.4, 0.0 + t, 0.0);
	PointBody4[1] = CP3(1.4, -0.1 + t, 0.0);
	PointBody4[2] = CP3(1.4, -0.2 + t, 0.0);
	PointBody4[3] = CP3(1.4, -0.3 + t, 0.0);

	revoBottom.ReadCubicBezierControlPoint(PointBody4);
	tranBottom.SetMatrix(revoBottom.GetVertexArrayName(), 48);
	tranBottom.Scale(nScaler, nScaler, nScaler);

	CP3 PointBottom1[4];
	PointBottom1[0] = CP3(0.0, P2[0].y - 0.3, 0.0);
	PointBottom1[1] = PointBottom1[0];
	PointBottom1[3] = CP3(P2[0].x, P2[0].y - 0.3, 0.0);
	PointBottom1[2] = PointBottom1[3];
	revoBottom1.ReadCubicBezierControlPoint(PointBottom1);
	tranBottom1.SetMatrix(revoBottom1.GetVertexArrayName(), 48);
	tranBottom1.Scale(nScaler, nScaler, nScaler);

	InitializeLightingScene();
	revoHead.patch.SetScene(pLight, pMaterial);//设置场景
	revoBody.patch.SetScene(pLight, pMaterial);//设置场景
	revoBottom.patch.SetScene(pLight, pMaterial);//设置场景
	revoBottom1.patch.SetScene(pLight, pMaterial);//设置场景

	texture.PrepareBitmap();//准备位图

	revoHead.patch.SetTexture(&texture);
	revoBody.patch.SetTexture(&texture);
	revoBottom.patch.SetTexture(&texture);
	revoBottom1.patch.SetTexture(&texture);
}

CTestView::~CTestView()
{
	if (pLight != NULL)
	{
		delete pLight;
		pLight = NULL;
	}
	if (pMaterial != NULL)
	{
		delete pMaterial;
		pMaterial = NULL;
	}
	texture.DeleteObject();
}

void CTestView::InitializeLightingScene(void)//初始化光照环境
{
	//设置光源属性
	nLightSourceNumber = 2;//光源个数
	pLight = new CLighting(nLightSourceNumber);//一维光源动态数组
	pLight->LightSource[0].SetPosition(1000, 1000, 1000);//设置光源位置坐标
	pLight->LightSource[1].SetPosition(-1000, 1000, 1000);//设置光源位置坐标
	for (int i = 0; i < nLightSourceNumber; i++)
	{
		pLight->LightSource[i].L_Diffuse = CRGB(0.50, 0.50, 0.50);//光源的漫反射颜色
		pLight->LightSource[i].L_Specular = CRGB(0.80, 0.80, 0.80);//光源镜面高光颜色
		pLight->LightSource[i].L_C0 = 1.0;//常数衰减因子
		pLight->LightSource[i].L_C1 = 0.0000001;//线性衰减因子
		pLight->LightSource[i].L_C2 = 0.00000001;//二次衰减因子
		pLight->LightSource[i].L_OnOff = TRUE;//光源开启
	}
	//设置材质属性
	pMaterial = new CMaterial;
	pMaterial->SetAmbient(CRGB(0.4847, 0.10, 0.075));//环境反射率
	pMaterial->SetDiffuse(CRGB(0.4852, 0.006, 0.026));//漫反射率
	pMaterial->SetSpecular(CRGB(0.4, 0.4, 0.4));//镜面反射率
	pMaterial->SetEmission(CRGB(0.20, 0.20, 0.20));//自身辐射的颜色
	pMaterial->SetExponent(80);//高光指数
}

BOOL CTestView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CView::PreCreateWindow(cs);
}

// CTestView 绘图

void CTestView::OnDraw(CDC* pDC)
{
	CTestDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 在此处为本机数据添加绘制代码
	DoubleBuffer(pDC);
}

void CTestView::DoubleBuffer(CDC* pDC)//双缓冲
{
	CRect rect;//定义客户区矩形
	GetClientRect(&rect);//获得客户区的大小
	pDC->SetMapMode(MM_ANISOTROPIC);//pDC自定义坐标系
	pDC->SetWindowExt(rect.Width(), rect.Height());//设置窗口范围
	pDC->SetViewportExt(rect.Width(), -rect.Height());//设置视区范围,x轴水平向右，y轴垂直向上
	pDC->SetViewportOrg(rect.Width() / 2, rect.Height() / 2);//客户区中心为原点
	CDC memDC;//内存DC
	memDC.CreateCompatibleDC(pDC);//创建一个与显示pDC兼容的内存memDC
	CBitmap NewBitmap, * pOldBitmap;//内存中承载的临时位图 
	NewBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());//创建兼容位图 
	pOldBitmap = memDC.SelectObject(&NewBitmap);//将兼容位图选入memDC 
	memDC.FillSolidRect(rect, RGB(0, 0, 0));//按原来背景填充客户区，否则是黑色
	memDC.SetMapMode(MM_ANISOTROPIC);//memDC自定义坐标系
	memDC.SetWindowExt(rect.Width(), rect.Height());
	memDC.SetViewportExt(rect.Width(), -rect.Height());
	memDC.SetViewportOrg(rect.Width() / 2, rect.Height() / 2);
	rect.OffsetRect(-rect.Width() / 2, -rect.Height() / 2);
	DrawObject(&memDC);//向memDC绘制图形
	pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memDC, -rect.Width() / 2, -rect.Height() / 2, SRCCOPY);//将内存memDC中的位图拷贝到显示pDC中
	memDC.SelectObject(pOldBitmap);//恢复位图
	NewBitmap.DeleteObject();//删除位图
}

void CTestView::DrawObject(CDC* pDC)//绘制图形
{
	CZBuffer* pZBuffer = new CZBuffer;
	pZBuffer->InitialDepthBuffer(1000, 1000, 2000);//初始化深度缓冲器
	revoHead.DrawRevolutionSurface(pDC, pZBuffer);
	revoBody.DrawRevolutionSurface(pDC, pZBuffer);
	revoBottom.DrawRevolutionSurface(pDC, pZBuffer);
	revoBottom1.DrawRevolutionSurface(pDC, pZBuffer);
	delete pZBuffer;

}

// CTestView 打印

BOOL CTestView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CTestView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CTestView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// CTestView 诊断

#ifdef _DEBUG
void CTestView::AssertValid() const
{
	CView::AssertValid();
}

void CTestView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CTestDoc* CTestView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTestDoc)));
	return (CTestDoc*)m_pDocument;
}
#endif //_DEBUG


// CTestView 消息处理程序


void CTestView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default
	switch (nChar)
	{
	case VK_UP:
		Alpha = +5;
		tranHead.RotateX(Alpha);
		tranBody.RotateX(Alpha);
		tranBottom.RotateX(Alpha);
		tranBottom1.RotateX(Alpha);
		break;
	case VK_DOWN:
		Alpha = -5;
		tranHead.RotateX(Alpha);
		tranBody.RotateX(Alpha);
		tranBottom.RotateX(Alpha);
		tranBottom1.RotateX(Alpha);
		break;
	case VK_LEFT:
		Beta = -5;
		tranHead.RotateY(Beta);
		tranBody.RotateY(Beta);
		tranBottom.RotateY(Beta);
		tranBottom1.RotateY(Beta);
		break;
	case VK_RIGHT:
		Beta = 5;
		tranHead.RotateY(Beta);
		tranBody.RotateY(Beta);
		tranBottom.RotateY(Beta);
		tranBottom1.RotateY(Beta);
		break;
	default:
		break;
	}
	Invalidate(false);
	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CTestView::OnGraphAnimation()
{
	// TODO: Add your command handler code here
	bPlay = !bPlay;
	if (bPlay)//设置定时器
		SetTimer(1, 150, NULL);
	else
		KillTimer(1);
}

void CTestView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default
	Alpha = 5, Beta = 5;
	/*tranBody.RotateX(Alpha);
	tranBottom.RotateX(Alpha);*/
	tranHead.RotateY(Beta);
	tranBody.RotateY(Beta);
	tranBottom.RotateY(Beta);
	tranBottom1.RotateY(Beta);
	Invalidate(FALSE);
	CView::OnTimer(nIDEvent);
}

void CTestView::OnUpdateGraphAnimation(CCmdUI* pCmdUI)
{
	// TODO: Add your command update UI handler code here
	if (bPlay)
		pCmdUI->SetCheck(TRUE);
	else
		pCmdUI->SetCheck(FALSE);
}