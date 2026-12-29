#include "CppUnitTest.h"
#include <windows.h>
#include <stddef.h>
#include <dmusici.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	template<class F>
	int	SlotOf(F f)
	{
		static_assert(sizeof(F) == sizeof(void*), "");
		const unsigned char*	p = *(const unsigned char* const*)&f;
		for(int nJumps = 0; p[0] == 0xE9 && nJumps < 4; nJumps++)
			p += 5 + *(const int*)(p + 1);
		for(int i = 0; i < 16; i++)
		{
			if(p[i] == 0xFF && p[i + 1] == 0x60)
				return p[i + 2] / 4;
			if(p[i] == 0xFF && p[i + 1] == 0xA0)
				return *(const int*)(p + i + 2) / 4;
			if(p[i] == 0xFF && p[i + 1] == 0x20)
				return 0;
		}
		Assert::Fail(L"not a vcall thunk");
		return -1;
	}
}

static_assert(sizeof(DMUS_OBJECTDESC) == 0x350, "");
static_assert(offsetof(DMUS_OBJECTDESC, dwValidData) == 0x04 && offsetof(DMUS_OBJECTDESC, guidClass) == 0x18, "");
static_assert(offsetof(DMUS_OBJECTDESC, llMemLength) == 0x340 && offsetof(DMUS_OBJECTDESC, pbMemData) == 0x348, "");
static_assert(sizeof(DMUS_AUDIOPARAMS) == 40, "");
static_assert(DMUS_E_LOADER_FAILEDOPEN == (HRESULT)0x88781182, "");

TEST_CLASS(DmusiciSlotTests)
{
public:
	TEST_METHOD(LoaderSlots)
	{
		Assert::AreEqual(3, SlotOf(&IDirectMusicLoader8::GetObject));
		Assert::AreEqual(5, SlotOf(&IDirectMusicLoader8::SetSearchDirectory));
		Assert::AreEqual(12, SlotOf(&IDirectMusicLoader8::CollectGarbage));
		Assert::AreEqual(13, SlotOf(&IDirectMusicLoader8::ReleaseObjectByUnknown));
		Assert::AreEqual(14, SlotOf(&IDirectMusicLoader8::LoadObjectFromFile));
		Assert::AreEqual(2, SlotOf(&IDirectMusicLoader8::Release));
	}

	TEST_METHOD(PerformanceSlots)
	{
		Assert::AreEqual(5, SlotOf(&IDirectMusicPerformance8::Stop));
		Assert::AreEqual(14, SlotOf(&IDirectMusicPerformance8::IsPlaying));
		Assert::AreEqual(34, SlotOf(&IDirectMusicPerformance::SetGlobalParam));
		Assert::AreEqual(38, SlotOf(&IDirectMusicPerformance8::CloseDown));
		Assert::AreEqual(44, SlotOf(&IDirectMusicPerformance8::InitAudio));
		Assert::AreEqual(45, SlotOf(&IDirectMusicPerformance8::PlaySegmentEx));
		Assert::AreEqual(48, SlotOf(&IDirectMusicPerformance8::CreateAudioPath));
		Assert::AreEqual(49, SlotOf(&IDirectMusicPerformance8::CreateStandardAudioPath));
		Assert::AreEqual(51, SlotOf(&IDirectMusicPerformance8::GetDefaultAudioPath));
	}

	TEST_METHOD(SegmentStyleAudioPathSlots)
	{
		Assert::AreEqual(6, SlotOf(&IDirectMusicSegment8::SetRepeats));
		Assert::AreEqual(18, SlotOf(&IDirectMusicSegment8::GetParam));
		Assert::AreEqual(19, SlotOf(&IDirectMusicSegment8::SetParam));
		Assert::AreEqual(27, SlotOf(&IDirectMusicSegment8::GetAudioPathConfig));
		Assert::AreEqual(29, SlotOf(&IDirectMusicSegment8::Download));
		Assert::AreEqual(30, SlotOf(&IDirectMusicSegment8::Unload));
		Assert::AreEqual(0, SlotOf(&IDirectMusicSegment::QueryInterface));
		Assert::AreEqual(7, SlotOf(&IDirectMusicStyle8::GetMotif));
		Assert::AreEqual(3, SlotOf(&IDirectMusicAudioPath::GetObjectInPath));
	}
};

TEST_CLASS(DirectMusicRuntimeTests)
{
public:
	TEST_METHOD_INITIALIZE(Com) { ::CoInitialize(NULL); }
	TEST_METHOD_CLEANUP(NoCom) { ::CoUninitialize(); }

	TEST_METHOD(LoaderAnswersThroughItsSlots)
	{
		IDirectMusicLoader8*	pLoader = NULL;
		Assert::AreEqual(S_OK, ::CoCreateInstance(CLSID_DirectMusicLoader, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicLoader8, (void**)&pLoader));
		Assert::IsNotNull(pLoader);
		WCHAR	wszDir[MAX_PATH] = L"";
		::GetTempPathW(MAX_PATH, wszDir);
		Assert::AreEqual(S_OK, pLoader->SetSearchDirectory(GUID_DirectMusicAllTypes, wszDir, FALSE));
		IDirectMusicSegment8*	pSegment = NULL;
		WCHAR	wszFile[] = L"maiki_no_such_segment.mid";
		Assert::AreEqual(DMUS_E_LOADER_FAILEDOPEN, pLoader->LoadObjectFromFile(CLSID_DirectMusicSegment, IID_IDirectMusicSegment8, wszFile, (void**)&pSegment));
		Assert::IsNull(pSegment);
		pLoader->CollectGarbage();
		pLoader->Release();
	}

	TEST_METHOD(ObjectsAnswerTheirIids)
	{
		IUnknown*	p = NULL;
		Assert::AreEqual(S_OK, ::CoCreateInstance(CLSID_DirectMusicPerformance, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicPerformance8, (void**)&p));
		p->Release();
		Assert::AreEqual(S_OK, ::CoCreateInstance(CLSID_DirectMusicSegment, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicSegment8, (void**)&p));
		p->Release();
		Assert::AreEqual(S_OK, ::CoCreateInstance(CLSID_DirectMusicStyle, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicStyle8, (void**)&p));
		p->Release();
		Assert::AreEqual(S_OK, ::CoCreateInstance(CLSID_DirectMusicChordMap, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusicChordMap, (void**)&p));
		p->Release();
	}
};
