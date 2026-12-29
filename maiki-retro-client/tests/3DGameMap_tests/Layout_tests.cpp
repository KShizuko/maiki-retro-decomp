#include "CppUnitTest.h"
#include <stddef.h>
#include "TerrainLayer.h"
#include "TerrainEffectManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(PassageInfo) == 12 && offsetof(PassageInfo, nIndex) == 8, "");
static_assert(sizeof(CMyPos) == 8, "");
static_assert(sizeof(TerrainEffectUnitInfo) == 144 && offsetof(TerrainEffectUnitInfo, dwDelay) == 128 && offsetof(TerrainEffectUnitInfo, nOffsetY) == 140, "");
static_assert(sizeof(LayerInfo) == 12 && offsetof(LayerInfo, sAltitude) == 4 && offsetof(LayerInfo, pLayer) == 8, "");
static_assert(sizeof(IndexLayerInfo) == 6, "");
static_assert(sizeof(CellInfo) == 16 && offsetof(CellInfo, m_bSearched) == 12, "");

TEST_CLASS(Layout_tests)
{
public:
	TEST_METHOD(TheTmeRecordFitsTheFiles)
	{
		Assert::AreEqual(144u, (unsigned)sizeof(TerrainEffectUnitInfo));
	}
};
