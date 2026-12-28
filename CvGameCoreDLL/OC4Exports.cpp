#include "CvGameCoreDLL.h"
#include "CoreAI.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvSelectionGroup.h"
#include "CvDeal.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvGameTextMgr.h"
#include <stdlib.h>
#include <new>

/*	openciv4: New file. The functions the engine calls under the SDK's names and
	signatures, which AdvCiv has under others (its ...External functions, exported
	through CvGameCoreDLL.def on 32-bit Windows), with other parameters, or in a
	header only. On macOS and Linux each gets the SDK function's name by the label
	below; on Windows CvGameCoreDLL-x64.def gives it. A member function without a
	struct as its result takes "this" like a first parameter on all of them. */
#ifdef _WIN32
	#define OC4_SDK(ret, name, label, params) extern "C" ret name params
#elif defined(__APPLE__)
	#define OC4_SDK(ret, name, label, params) \
		extern "C" __attribute__((visibility("default"), used)) ret name params __asm__("__" label); \
		extern "C" ret name params
#else
	#define OC4_SDK(ret, name, label, params) \
		extern "C" __attribute__((visibility("default"), used)) ret name params __asm__("_" label); \
		extern "C" ret name params
#endif

#if !defined(USE_MEMMANAGER) && !defined(_WIN32)
/*	The engine takes these from the game core on macOS and Linux and does not start
	without them; K-Mod has them off outside debug builds. Memory comes zeroed; the C
	library's heap, which the engine frees from too. (As in the Realism Invictus port.) */
static void* oc4New(size_t size)
{
	void* p = calloc(1, size > 0 ? size : 1);
	if (p == NULL)
		throw std::bad_alloc();
	return p;
}
__attribute__((visibility("default"))) void* operator new(size_t size) { return oc4New(size); }
__attribute__((visibility("default"))) void* operator new[](size_t size) { return oc4New(size); }
__attribute__((visibility("default"))) void operator delete(void* p) noexcept { free(p); }
__attribute__((visibility("default"))) void operator delete[](void* p) noexcept { free(p); }
#endif

int CvGlobals::getDefineINTExternal(char const* szName) const
{
	/*	(Not the version without a default: it has the name that the wrapper below
		gives itself, and with clang on Linux this would then call that wrapper.) */
	return getDefineINT(szName, 0);
}

OC4_SDK(void, OC4_CvGameTextMgr_setUnitHelp, "ZN13CvGameTextMgr11setUnitHelpER15CvWStringBufferPK6CvUnitbb", (CvGameTextMgr* p, CvWStringBuffer& szString, CvUnit const* pUnit, bool bOneLine, bool bShort))
{
	p->setUnitHelp(szString, pUnit, bOneLine, bShort);
}

OC4_SDK(void, OC4_CvGameTextMgr_setCityBarHelp, "ZN13CvGameTextMgr14setCityBarHelpER15CvWStringBufferP6CvCity", (CvGameTextMgr* p, CvWStringBuffer& szString, CvCity* pCity))
{
	p->setCityBarHelp(szString, *pCity);
}

OC4_SDK(bool, OC4_CvSelectionGroup_canStartMission, "ZN16CvSelectionGroup15canStartMissionEiiiP6CvPlotbb", (CvSelectionGroup* p, int iMission, int iData1, int iData2, CvPlot* pPlot, bool bTestVisible, bool bUseCache))
{
	return p->canStartMission((MissionTypes)iMission, iData1, iData2, pPlot, bTestVisible, bUseCache);
}

OC4_SDK(bool, OC4_CvMap_isWrapX, "ZN5CvMap7isWrapXEv", (CvMap* p))
{
	return p->isWrapXExternal();
}

OC4_SDK(bool, OC4_CvMap_isWrapY, "ZN5CvMap7isWrapYEv", (CvMap* p))
{
	return p->isWrapYExternal();
}

OC4_SDK(void, OC4_CvGame_normalizeStartingPlots, "ZN6CvGame22normalizeStartingPlotsEv", (CvGame* p))
{
	p->normalizeStartingPlotsExternal();
}

OC4_SDK(CvDeal*, OC4_CvGame_nextDeal, "ZN6CvGame8nextDealEPib", (CvGame* p, int* pIterIdx, bool bRev))
{
	return p->nextDeal(pIterIdx, bRev);
}

OC4_SDK(CvDeal*, OC4_CvGame_firstDeal, "ZN6CvGame9firstDealEPib", (CvGame* p, int* pIterIdx, bool bRev))
{
	return p->firstDeal(pIterIdx, bRev);
}

OC4_SDK(int, OC4_CvGlobals_getMAX_TEAMS, "ZN9CvGlobals12getMAX_TEAMSEv", (CvGlobals* p))
{
	return MAX_TEAMS;
}

OC4_SDK(int, OC4_CvGlobals_getMAX_PLAYERS, "ZN9CvGlobals14getMAX_PLAYERSEv", (CvGlobals* p))
{
	return MAX_PLAYERS;
}

OC4_SDK(int, OC4_CvGlobals_getNumColorInfos, "ZN9CvGlobals16getNumColorInfosEv", (CvGlobals* p))
{
	return p->getNumColorInfos();
}

OC4_SDK(int, OC4_CvGlobals_getBARBARIAN_TEAM, "ZN9CvGlobals17getBARBARIAN_TEAMEv", (CvGlobals* p))
{
	return BARBARIAN_TEAM;
}

OC4_SDK(int, OC4_CvGlobals_getNumEffectInfos, "ZN9CvGlobals17getNumEffectInfosEv", (CvGlobals* p))
{
	return p->getNumEffectInfos();
}

OC4_SDK(int, OC4_CvGlobals_getBARBARIAN_PLAYER, "ZN9CvGlobals19getBARBARIAN_PLAYEREv", (CvGlobals* p))
{
	return BARBARIAN_PLAYER;
}

OC4_SDK(int, OC4_CvGlobals_getNumTechInfos, "ZN9CvGlobals15getNumTechInfosEv", (CvGlobals* p))
{
	return p->getNumTechInfos();
}

OC4_SDK(int, OC4_CvGlobals_getNumCivicInfos, "ZN9CvGlobals16getNumCivicInfosEv", (CvGlobals* p))
{
	return p->getNumCivicInfos();
}

OC4_SDK(int, OC4_CvGlobals_getNumReligionInfos, "ZN9CvGlobals19getNumReligionInfosEv", (CvGlobals* p))
{
	return p->getNumReligionInfos();
}

OC4_SDK(int, OC4_CvGlobals_getNumLandscapeInfos, "ZN9CvGlobals20getNumLandscapeInfosEv", (CvGlobals* p))
{
	return p->getNumLandscapeInfos();
}

OC4_SDK(int, OC4_CvGlobals_getNumGameOptionInfos, "ZN9CvGlobals21getNumGameOptionInfosEv", (CvGlobals* p))
{
	return NUM_GAMEOPTION_TYPES;
}

OC4_SDK(int, OC4_CvGlobals_getNumWaterPlaneInfos, "ZN9CvGlobals21getNumWaterPlaneInfosEv", (CvGlobals* p))
{
	return p->getNumWaterPlaneInfos();
}

OC4_SDK(int, OC4_CvGlobals_getNumEntityEventInfos, "ZN9CvGlobals22getNumEntityEventInfosEv", (CvGlobals* p))
{
	return p->getNumEntityEventInfos();
}

OC4_SDK(CvMap*, OC4_CvGlobals_getMap, "ZN9CvGlobals6getMapEv", (CvGlobals* p))
{
	return &p->getMapExternal();
}

OC4_SDK(CvGameAI*, OC4_CvGlobals_getGame, "ZN9CvGlobals7getGameEv", (CvGlobals* p))
{
	return &p->getGameExternal();
}

OC4_SDK(CLLNode<IDInfo>*, OC4_CvSelectionGroup_headUnitNodeC, "ZNK16CvSelectionGroup12headUnitNodeEv", (CvSelectionGroup const* p))
{
	return p->headUnitNodeExternal();
}

OC4_SDK(CLLNode<IDInfo>*, OC4_CvSelectionGroup_nextUnitNodeC, "ZNK16CvSelectionGroup12nextUnitNodeEP7CLLNodeI6IDInfoE", (CvSelectionGroup const* p, CLLNode<IDInfo>* pNode))
{
	return p->nextUnitNodeExternal(pNode);
}

OC4_SDK(CvPlot*, OC4_CvMap_plotByIndexC, "ZNK5CvMap11plotByIndexEi", (CvMap const* p, int iIndex))
{
	return p->plotByIndexExternal(iIndex);
}

OC4_SDK(int, OC4_CvMap_numPlotsC, "ZNK5CvMap8numPlotsEv", (CvMap const* p))
{
	return p->numPlotsExternal();
}

OC4_SDK(CLLNode<TradeData>*, OC4_CvDeal_headFirstTradesNodeC, "ZNK6CvDeal19headFirstTradesNodeEv", (CvDeal const* p))
{
	return p->headFirstTradesNodeExternal();
}

OC4_SDK(CLLNode<TradeData>*, OC4_CvDeal_nextFirstTradesNodeC, "ZNK6CvDeal19nextFirstTradesNodeEP7CLLNodeI9TradeDataE", (CvDeal const* p, CLLNode<TradeData>* pNode))
{
	return p->nextFirstTradesNodeExternal(pNode);
}

OC4_SDK(CLLNode<TradeData>*, OC4_CvDeal_headSecondTradesNodeC, "ZNK6CvDeal20headSecondTradesNodeEv", (CvDeal const* p))
{
	return p->headSecondTradesNodeExternal();
}

OC4_SDK(CLLNode<TradeData>*, OC4_CvDeal_nextSecondTradesNodeC, "ZNK6CvDeal20nextSecondTradesNodeEP7CLLNodeI9TradeDataE", (CvDeal const* p, CLLNode<TradeData>* pNode))
{
	return p->nextSecondTradesNodeExternal(pNode);
}

OC4_SDK(bool, OC4_CvPlayer_canResearchC, "ZNK8CvPlayer11canResearchE9TechTypesb", (CvPlayer const* p, TechTypes eTech, bool bTrade))
{
	return p->canResearch(eTech, bTrade);
}

OC4_SDK(bool, OC4_CvTeam_isAtWarC, "ZNK6CvTeam7isAtWarE9TeamTypes", (CvTeam const* p, TeamTypes eIndex))
{
	return p->isAtWarExternal(eIndex);
}

OC4_SDK(bool, OC4_CvUnit_isPromotionReadyC, "ZNK6CvUnit16isPromotionReadyEv", (CvUnit const* p))
{
	return p->isPromotionReadyExternal();
}

OC4_SDK(PlayerColorTypes, OC4_CvPlayer_getPlayerColorC, "ZNK8CvPlayer14getPlayerColorEv", (CvPlayer const* p))
{
	return p->getPlayerColorExternal();
}

OC4_SDK(int, OC4_CvGlobals_getDefineINTC, "ZNK9CvGlobals12getDefineINTEPKc", (CvGlobals const* p, char const* szName))
{
	return p->getDefineINTExternal(szName);
}

OC4_SDK(int, OC4_CvGlobals_getNumMissionInfosC, "ZNK9CvGlobals18getNumMissionInfosEv", (CvGlobals const* p))
{
	return NUM_MISSION_TYPES;
}
