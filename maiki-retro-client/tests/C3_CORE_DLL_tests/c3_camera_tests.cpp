#include "CppUnitTest.h"
#include "c3_camera.h"
#include "c3_main.h"
#include <math.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	D3DXVECTOR3 Times(const D3DXVECTOR3& v, const D3DXMATRIX& m)
	{
		return D3DXVECTOR3(v.x * m._11 + v.y * m._21 + v.z * m._31 + m._41,
		                   v.x * m._12 + v.y * m._22 + v.z * m._32 + m._42,
		                   v.x * m._13 + v.y * m._23 + v.z * m._33 + m._43);
	}
	void Camera(C3Camera& c, D3DXVECTOR3* from, D3DXVECTOR3* to)
	{
		memset(&c, 0, sizeof(c));
		c.lpFrom = from; c.lpTo = to; c.nFrame = 1;
		c.fNear = 10.0f; c.fFar = 1000.0f; c.fFov = D3DX_PI / 4;
	}
}

TEST_CLASS(CameraTests)
{
public:
	TEST_METHOD(TheViewPutsTheEyeAtTheOriginAndTheTargetAhead)
	{
		D3DXVECTOR3 from[2] = { D3DXVECTOR3(0, 0, 0), D3DXVECTOR3(100, 200, -300) };
		D3DXVECTOR3 to[2] = { D3DXVECTOR3(0, 0, 0), D3DXVECTOR3(100, 200, 0) };
		C3Camera c; Camera(c, from, to);
		Assert::IsTrue(Camera_BuildView(&c, false) != FALSE);
		D3DXVECTOR3 eye = Times(from[1], g_ViewMatrix), target = Times(to[1], g_ViewMatrix);
		Assert::AreEqual(0.0f, eye.x, 1e-3f); Assert::AreEqual(0.0f, eye.y, 1e-3f); Assert::AreEqual(0.0f, eye.z, 1e-3f);
		Assert::AreEqual(0.0f, target.x, 1e-3f); Assert::AreEqual(0.0f, target.y, 1e-3f);
		Assert::AreEqual(300.0f, target.z, 1e-2f, L"the frame's target, 300 ahead on +z (left-handed)");
	}

	TEST_METHOD(ThePerspectiveFollowsTheDisplaysShape)
	{
		D3DDISPLAYMODE saved = g_DisplayMode;
		g_DisplayMode.Width = 1024; g_DisplayMode.Height = 768;
		C3Camera c; D3DXVECTOR3 v[2]; Camera(c, v, v);
		Assert::IsTrue(Camera_BuildProject(&c, false) != FALSE);
		D3DXMATRIX p = g_ProjectMatrix;
		g_DisplayMode = saved;
		float ys = 1.0f / tanf(c.fFov / 2);
		Assert::AreEqual(ys / (1024.0f / 768.0f), p._11, 1e-4f);
		Assert::AreEqual(ys, p._22, 1e-4f);
		Assert::AreEqual(1000.0f / 990.0f, p._33, 1e-4f);
		Assert::AreEqual(1.0f, p._34);
		Assert::AreEqual(-10.0f * 1000.0f / 990.0f, p._43, 1e-3f);
		Assert::AreEqual(0.0f, p._44);
	}

	TEST_METHOD(TheOrthographicProjection)
	{
		C3Camera c; D3DXVECTOR3 v[2]; Camera(c, v, v);
		Assert::IsTrue(Camera_BuildOrtho(&c, 1024, 768, false) != FALSE);
		D3DXMATRIX p = g_ProjectMatrix;
		Assert::AreEqual(2.0f / 1024, p._11, 1e-6f);
		Assert::AreEqual(2.0f / 768, p._22, 1e-6f);
		Assert::AreEqual(1.0f / 990, p._33, 1e-6f);
		Assert::AreEqual(-10.0f / 990, p._43, 1e-6f);
		Assert::AreEqual(1.0f, p._44);
	}
};
