#include "CppUnitTest.h"
#include "c3_key.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(C3Frame) == 16, "");

namespace
{
	C3Frame	Frame(int nFrame, float f, BOOL b, int n)
	{
		C3Frame c;
		c.nFrame = nFrame; c.fParam[0] = f; c.bParam[0] = b; c.nParam[0] = n;
		return c;
	}
}

TEST_CLASS(KeyTests)
{
public:
	TEST_METHOD(AlphaInterpolates)
	{
		C3Frame f[3] = { Frame(10, 0.0f, 0, 0), Frame(20, 1.0f, 0, 0), Frame(40, 0.5f, 0, 0) };
		C3Key k;
		Key_Clear(&k);
		float a = -1;
		Assert::IsFalse(Key_ProcessAlpha(&k, 5, 50, &a) != FALSE);
		k.dwAlphas = 3; k.lpAlphas = f;
		Assert::IsTrue(Key_ProcessAlpha(&k, 5, 50, &a) != FALSE);		Assert::AreEqual(0.0f, a);
		Assert::IsTrue(Key_ProcessAlpha(&k, 10, 50, &a) != FALSE);	Assert::AreEqual(0.0f, a);
		Assert::IsTrue(Key_ProcessAlpha(&k, 15, 50, &a) != FALSE);	Assert::AreEqual(0.5f, a);
		Assert::IsTrue(Key_ProcessAlpha(&k, 30, 50, &a) != FALSE);	Assert::AreEqual(0.75f, a);
		Assert::IsTrue(Key_ProcessAlpha(&k, 45, 50, &a) != FALSE);	Assert::AreEqual(0.5f, a);
	}

	TEST_METHOD(DrawAndChangeTexAtTheirFrame)
	{
		C3Frame d[2] = { Frame(3, 0, TRUE, 0), Frame(7, 0, FALSE, 0) };
		C3Frame t[1] = { Frame(4, 0, 0, 12) };
		C3Key k;
		Key_Clear(&k);
		k.dwDraws = 2; k.lpDraws = d; k.dwChangeTexs = 1; k.lpChangeTexs = t;
		BOOL b = 2;
		Assert::IsTrue(Key_ProcessDraw(&k, 3, &b) != FALSE);	Assert::AreEqual(TRUE, b);
		Assert::IsTrue(Key_ProcessDraw(&k, 7, &b) != FALSE);	Assert::AreEqual(FALSE, b);
		Assert::IsFalse(Key_ProcessDraw(&k, 5, &b) != FALSE);
		int n = -1;
		Assert::IsTrue(Key_ProcessChangeTex(&k, 4, &n) != FALSE);	Assert::AreEqual(12, n);
		Assert::IsFalse(Key_ProcessChangeTex(&k, 3, &n) != FALSE);
	}
};
