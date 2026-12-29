#include "CppUnitTest.h"
#include <stddef.h>
#include "m_map.h"
#include "3DRoleData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(LineVertex) == 20 && offsetof(LineVertex, rhw) == 12 && offsetof(LineVertex, color) == 16, "");
static_assert(sizeof(MAPVERTEX) == 32 && offsetof(MAPVERTEX, nx) == 12 && offsetof(MAPVERTEX, u) == 24, "");
static_assert(sizeof(StatusEffectInfo) == 136 && offsetof(StatusEffectInfo, sz3DEffect) == 8 && offsetof(StatusEffectInfo, sz2DEffect) == 72, "");

TEST_CLASS(Layout_tests)
{
public:
	TEST_METHOD(TheVertexStridesMatchTheirFvf)
	{
		Assert::AreEqual(sizeof(float) * 4 + sizeof(D3DCOLOR), sizeof(LineVertex));
		Assert::AreEqual(sizeof(float) * (3 + 3 + 2), sizeof(MAPVERTEX));
	}
};
