#ifdef	_DEBUG
#define	REFUSALS_CHECKED	0
#else
#define	REFUSALS_CHECKED	1
#endif
#include "CppUnitTest.h"
#include "define.h"
#include "Fact.h"
#include "SymbolTable.h"
#include "Syntax.h"
#include "I_AiCenter.h"
#include "i_mydb.h"
#include "RuleSet.h"
#include <string>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct RuleRow { int id; const char* mode; const char* condition; const char* result; int priority; };

	class CFakeRecordset : public IRecordset
	{
	public:
		explicit CFakeRecordset(const std::vector<RuleRow>& set) : m_set(set), m_idx(0) {}
		virtual	void	Release()						{ delete this; }
		virtual UINT	RecordCount()					{ return (UINT)m_set.size(); }
		virtual bool	MoveNext()						{ return ++m_idx < (int)m_set.size(); }
		virtual int		GetInt(int nIdx)
		{
			if(m_idx >= (int)m_set.size())	return 0;
			switch(nIdx) { case RULEDATA_ID: return m_set[m_idx].id; case RULEDATA_PRIORITY: return m_set[m_idx].priority; }
			return 0;
		}
		virtual LPCTSTR	GetStr(int nIdx)
		{
			if(m_idx >= (int)m_set.size())	return "";
			switch(nIdx) { case RULEDATA_MODE: return m_set[m_idx].mode; case RULEDATA_CONDITION: return m_set[m_idx].condition;
							case RULEDATA_RESULT: return m_set[m_idx].result; }
			return "";
		}
	protected:
		virtual ~CFakeRecordset()						{}
		std::vector<RuleRow>	m_set;
		int						m_idx;
	};

	class CFakeDatabase : public IDatabase
	{
	public:
		virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty = true)
		{
			m_setQueries.push_back(szSQL);
			if(strstr(szSQL, _TBL_RULE))
				return new CFakeRecordset(m_setRules);
			return new CFakeRecordset(std::vector<RuleRow>());
		}
		virtual	void	Release()						{}
		std::vector<RuleRow>		m_setRules;
		std::vector<std::string>	m_setQueries;
	};

	class CFakeOwner : public IAiCenterOwner
	{
	public:
		virtual unsigned long	GetID()				{ return 7; }
		virtual bool	CheckCondition(bool bLogicNot, int idxFactFunction, VarTypeSetRef setParam, ARGUMENT_SET* psetArgument)	{ return false; }
		virtual int		Priority2Durable(int nPriority)	{ return nPriority * 2; }
	};

	CSymbolTable*	NewTable()
	{
		CSymbolTable*	p = CSymbolTable::CreateNew();
		p->Create(SYSTEM_FACT_ID_BEGIN);
		return p;
	}
}

TEST_CLASS(SyntaxTests)
{
public:
	TEST_METHOD(SymbolsAreNumberedInOrder)
	{
		CSymbolTable*	p = NewTable();
		Assert::AreEqual((unsigned long)SYSTEM_FACT_ID_BEGIN, p->GetSymbolID("Mode"));
		Assert::AreEqual((unsigned long)SYSTEM_FACT_ID_BEGIN + 1, p->GetSymbolID("Look"));
		Assert::AreEqual((unsigned long)SYSTEM_FACT_ID_BEGIN, p->GetSymbolID("Mode"));
		Assert::IsTrue(p->AddSymbol("dump", 1001));
		Assert::AreEqual("dump", p->FindSymbolByID(1001));
		Assert::AreEqual("Look", p->FindSymbolByID(SYSTEM_FACT_ID_BEGIN + 1));
		Assert::IsNull(p->FindSymbolByID(5));
		p->Release();
	}

	TEST_METHOD(AnalyzesAFact)
	{
		CSymbolTable*	p = NewTable();
		CFact	fact, pattern;
		Assert::IsTrue(AnalyzeFact(p, " TalkToMe <\"bob\", -3>( x , \"hi there\" )", &fact, &pattern));
		Assert::IsFalse(fact.IsLogicNot());
		Assert::AreEqual(p->GetSymbolID("TalkToMe"), fact.GetType());
		VarTypeSetRef	set = fact.GetParamSet();
		Assert::AreEqual(4, set.Size());
		Assert::IsTrue(set[0].IsStringType());
		Assert::AreEqual("bob", (LPCTSTR)static_cast<String>(set[0]));
		Assert::IsTrue(set[1].IsIntType());
		Assert::AreEqual(-3, static_cast<int>(set[1]));
		Assert::IsTrue(set[2].IsSymbolType());
		Assert::AreEqual("x", (LPCTSTR)static_cast<String>(set[2]));
		Assert::AreEqual("hi there", (LPCTSTR)static_cast<String>(set[3]));
		Assert::IsTrue(pattern.IsLogicNot());
		Assert::AreEqual(4, pattern.GetParamSet().Size());
		Assert::IsTrue(pattern.GetParamSet()[1].IsIntType());
		Assert::IsFalse(pattern.GetParamSet()[2].IsValid());
		p->Release();
	}

	TEST_METHOD(AnalyzesANegationAndRefusesBadText)
	{
		CSymbolTable*	p = NewTable();
		CFact	fact;
		Assert::IsTrue(AnalyzeFact(p, "!Mode(_,1)", &fact));
		Assert::IsTrue(fact.IsLogicNot());
		Assert::AreEqual(2, fact.GetParamSet().Size());
#if	REFUSALS_CHECKED
		Assert::IsFalse(AnalyzeFact(p, "9Mode", &fact));
		Assert::IsFalse(AnalyzeFact(p, "Mode(1", &fact));
		Assert::IsFalse(AnalyzeFact(p, "Mode(1) junk", &fact));
#endif
		p->Release();
	}

	TEST_METHOD(AnalyzesAFactSet)
	{
		CSymbolTable*	p = NewTable();
		CFactArray	set;
		Assert::IsTrue(AnalyzeFactSet(p, "Look<1>, !Mode(a,\"b,c\") , Talk", &set));
		Assert::AreEqual(3, set.Size());
		Assert::IsTrue(set[1].IsLogicNot());
		Assert::AreEqual("b,c", (LPCTSTR)static_cast<String>(set[1].GetParamSet()[1]));
		Assert::AreEqual(0, set[2].GetParamSet().Size());
		p->Release();
	}

	TEST_METHOD(ReplacesSymbolsByArguments)
	{
		CSymbolTable*	p = NewTable();
		CFact	fact;
		Assert::IsTrue(AnalyzeFact(p, "Reply<x>(7)", &fact));
		ARGUMENT_SET	setArg;
		setArg.Add("x", VarType("bob", VarType::TYPE_STRING));
		Assert::IsTrue(ReplaceSymbol(&fact, setArg));
		Assert::AreEqual("bob", (LPCTSTR)static_cast<String>(fact.GetParamSet()[0]));
		Assert::AreEqual(7, static_cast<int>(fact.GetParamSet()[1]));
		CFact	fact2;
		Assert::IsTrue(AnalyzeFact(p, "Reply<y>", &fact2));
#if	REFUSALS_CHECKED
		Assert::IsFalse(ReplaceSymbol(&fact2, setArg));
#endif
		p->Release();
	}
};

TEST_CLASS(MatchParamTests)
{
public:
	TEST_METHOD(BindsAndChecks)
	{
		CSymbolTable*	p = NewTable();
		CFact	fact, rule, rule2, rule3;
		Assert::IsTrue(AnalyzeFact(p, "F(1,\"s\",1)", &fact));
		Assert::IsTrue(AnalyzeFact(p, "F(x,_,x)", &rule));
		Assert::IsTrue(AnalyzeFact(p, "F(x,_,2)", &rule2));
		Assert::IsTrue(AnalyzeFact(p, "F(x,y,y)", &rule3));
		ARGUMENT_SET	setArg;
		Assert::IsTrue(IAiCenter::MatchParam(fact.GetParamSet(), rule.GetParamSet(), &setArg));
		Assert::AreEqual(1, (int)setArg.Size());
		Assert::AreEqual(1, static_cast<int>(setArg["x"]));
		ARGUMENT_SET	setArg2;
		Assert::IsFalse(IAiCenter::MatchParam(fact.GetParamSet(), rule2.GetParamSet(), &setArg2));
		ARGUMENT_SET	setArg3;
		Assert::IsFalse(IAiCenter::MatchParam(fact.GetParamSet(), rule3.GetParamSet(), &setArg3));
		p->Release();
	}
};

TEST_CLASS(AiCenterTests)
{
public:
	TEST_METHOD(ARuleTurnsAFactIntoAnAction)
	{
		CFakeOwner		owner;
		CFakeDatabase	db;
		RuleRow	row = { 1, "TalkToMe<who>(_)", "", "Reply<who>", 1 };
		db.m_setRules.push_back(row);
		Array<String>	setFunction, setAction;
		setFunction.Push("IsNear");
		setAction.Push("Reply");

		IAiCenter*	pAi = IAiCenter::CreateNew();
		Assert::IsTrue(pAi->Create(&owner, &db, setFunction, setAction, 0));
		Assert::AreEqual(2, (int)db.m_setQueries.size());
		Assert::AreEqual("SELECT * FROM cq_fact WHERE owner_id=7", db.m_setQueries[0].c_str());
		Assert::AreEqual("SELECT * FROM cq_rule WHERE owner_id=7 || owner_id=0", db.m_setQueries[1].c_str());

		int			idxAction = -1;
		VarTypeSet	setParam;
		Assert::IsFalse(pAi->FetchAction(&idxAction, &setParam));
		pAi->AddFact("TalkToMe<\"bob\">(\"hello\")", 50);
		for(int i = 0; i < 4; i++)
			pAi->OnTimer();
		Assert::AreEqual(4, pAi->Now());
		Assert::IsTrue(pAi->FetchAction(&idxAction, &setParam));
		Assert::AreEqual(0, idxAction);
		Assert::AreEqual(1, setParam.Size());
		Assert::AreEqual("bob", (LPCTSTR)static_cast<String>(setParam[0]));
		Assert::IsFalse(pAi->FetchAction(&idxAction, &setParam));
		pAi->Release();
	}

	TEST_METHOD(NoFactNoAction)
	{
		CFakeOwner		owner;
		CFakeDatabase	db;
		RuleRow	row = { 1, "TalkToMe<who>(_)", "", "Reply<who>", 1 };
		db.m_setRules.push_back(row);
		Array<String>	setFunction, setAction;
		setAction.Push("Reply");
		IAiCenter*	pAi = IAiCenter::CreateNew();
		Assert::IsTrue(pAi->Create(&owner, &db, setFunction, setAction, 0));
		pAi->AddFact("TalkToMe<\"bob\">(\"hello\")", 1);
		for(int i = 0; i < 3; i++)
			pAi->OnTimer();
		int			idxAction = -1;
		VarTypeSet	setParam;
		while(pAi->FetchAction(&idxAction, &setParam))
			;
		for(int i = 0; i < 4; i++)
			pAi->OnTimer();
		Assert::IsFalse(pAi->FetchAction(&idxAction, &setParam));
		pAi->Release();
	}
};
