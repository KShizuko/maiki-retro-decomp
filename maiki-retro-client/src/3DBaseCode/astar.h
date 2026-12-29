#ifndef PROGRAM_ASTAR
#define PROGRAM_ASTAR


#include "template.h"

const int MAXSEARCHSTEP		= 400;

enum BODYSIZE{
	BODILY0					= 0,
	BODILY1					= 1,
	BODILY4					= 4,
};

class STEPDATA{

private:
	int					nStepCount;
	char				cStepWay[ MAXSEARCHSTEP * 2 + 3 ];
	BODYSIZE			eBodySize;

public:
	STEPDATA( void ) : nStepCount( 0 ) {};
	STEPDATA( BODYSIZE bs ) : nStepCount( 0 ), eBodySize( bs ) {};

	int RemainSteps( void )
		{ return nStepCount; }
	void ClearStep( void )
		{ nStepCount = 0; }
	void AddStep( int nC )
		{ nStepCount += nC; };
	void SetStep( int nC )
		{ nStepCount = nC; };
	char GetNextStep( void )
		{ return cStepWay[ --nStepCount ]; }
	char * GetStepArray( void )
		{ return cStepWay; }
	char * GetStepArrayTail( void )
		{ return cStepWay + nStepCount; }
	void SetBodySize( BODYSIZE eSize )
		{ eBodySize = eSize; }
	BODYSIZE GetBodySize( void )
		{ return eBodySize; }
};

#define ASTAR_UNSTAY		( ASTAR_NODE * )0xffffffffL
#define ASTAR_INSTAY		( ASTAR_NODE * )NULL

const int ASTACKBUFFSIZE	= MAXSEARCHSTEP * 8 * 8 + 10;
const int ASTARBUFFSIZE		= MAXSEARCHSTEP * 8 + 10;
const unsigned int ASTAR_HASMAN		= 0x00000001L;

const char INSTAY			= 0;
const char UNSTAY			= 1;

const char INOPEN			= 1;
const char INCLOSE			= 2;
const char OTHERWISE		= 0;

struct ASTAR_NODE{
	int				nG, nH, nF;
	int				nX, nY;
	int				nNumber;
	ASTAR_NODE		* pParent;
	ASTAR_NODE		* pChild[8];
	ASTAR_NODE		* pNextNode;
	char			cWhere, cDirect;
};

class ASTAR_8WAY{

private:
	class ASTAR_IDX{
	private:
		ASTAR_NODE			* pAN;
		unsigned int		unCount;
	public:

		void SetUnstay( void )
			{ pAN = ASTAR_UNSTAY; };
		void SetStay( void )
			{ pAN = ASTAR_INSTAY; };
		void SetStay( char cS )
			{ pAN = ( cS == UNSTAY )? ASTAR_UNSTAY : ASTAR_INSTAY; };
		void SetHasman( void )
			{ unCount |= ASTAR_HASMAN; };
		void SetNoman( void )
			{ unCount = unCount & ( ~ASTAR_HASMAN ); };
		void SetCount( unsigned int unC )
			{ unCount = ( unCount & 0xf ) | unC; };
		bool IsAvail( unsigned int unC )
			{ return ( unCount >= unC ); };
		bool IsUnstay( void )
			{ return ( pAN == ASTAR_UNSTAY ); };
		bool IsUnstayCM( void )
			{ return ( ( pAN == ASTAR_UNSTAY ) || ( unCount & ASTAR_HASMAN ) ); };
		void SetNode( ASTAR_NODE * pN )
			{ pAN = pN; };
		ASTAR_NODE * GetNode( void )
			{ return pAN; };
		char GetStay( void )
			{ return ( pAN == ASTAR_UNSTAY ); };
	};

	class CHAINASN_C{
	protected:
		ASTAR_NODE			* pNode;

	public:
		CHAINASN_C( void ) : pNode( NULL ) {};

		bool IsEmpty( void )
			{ return ( pNode == NULL ); };
		ASTAR_NODE * Get( void )
			{
				if( pNode == NULL ) return NULL;
				ASTAR_NODE * pTemp = pNode;
				pNode = pNode->pNextNode;
				return pTemp;
			}
		void Insert( ASTAR_NODE * pN )
			{ pN->pNextNode = pNode; pNode = pN; pNode->cWhere = INCLOSE; };
		void Clear( void )
			{ pNode = NULL; };
	};

	class CHAINASN_O : public CHAINASN_C{
	public:
		void Insert( ASTAR_NODE * );
	};

	int						nMapWidth;
	int						nMapHeight;
	ASTAR_IDX *				pAStarIdx;
	unsigned int			unPathCount;

	int						MAN_BODILY_OFFSET[ BODILY4 ];
	int						MAN_BODILY_AROUND[ 8 ];
	int						LINEOFF[ 8 ];

	STACK< ASTAR_NODE *, ASTACKBUFFSIZE >		AstarStack;
	FILOMEMORY< ASTAR_NODE, ASTARBUFFSIZE >		AstarNode;

	CHAINASN_O				OpenChain;
	CHAINASN_C				CloseChain;

	int					nEndX, nEndY;
	ASTAR_IDX			* pEndASI;
	STEPDATA			* pStepPtr;
	BODYSIZE			BSize;

protected:
	ASTAR_NODE * ReturnBestNode( void );
	int GenerateSuccessorsNoMan( ASTAR_NODE * );
	int GenerateSuccessorsHasMan( ASTAR_NODE * );
	void FreeNodes( void );
	void PropagateDown( ASTAR_NODE * );

	inline void ClearAstarIdx( void );
	int CheckContinue( int, int, int &, int & );
	int CheckFront( int, int, int, int, int );
	char CalculateWay( ASTAR_NODE *, ASTAR_NODE * );
	char CalculateMirrWay( ASTAR_NODE *, ASTAR_NODE * );
	int Calculate( int nSX, int nSY, int nTX, int nTY )
		{ return ( ( nTX - nSX ) * ( nTX - nSX ) + ( nTY - nSY ) * ( nTY - nSY ) ) << 2; }

	bool TestStayHasMan( ASTAR_IDX *, BODYSIZE );
	bool TestStayNoMan( ASTAR_IDX *, BODYSIZE );

public:
	ASTAR_8WAY( void );
	~ASTAR_8WAY( void ){ Release(); }

	int InitAStar( int, int );
	void SetSafelyZone( void );
	void Release( void );

	void SetAStarAtr( int nX, int nY, char cArt )
		{ SetAStarAtr( nMapWidth * nY + nX, cArt ); }
	void SetAStarAtr( int nCount, char cArt )
		{ pAStarIdx[ nCount ].SetStay( cArt ); };
	char GetAStarAtr( int nX, int nY )
		{ return GetAStarAtr( nMapWidth * nY + nX ); }
	char GetAStarAtr( int nC )
		{ return pAStarIdx[ nC ].GetStay(); };
	void SetManInAStarAtr( int nX, int nY, BODYSIZE cType )
		{ SetManInAStarAtr( nMapWidth * nY + nX, cType ); }
	void SetManInAStarAtr( int, BODYSIZE );
	void ClrManInAStarAtr( int nX, int nY, BODYSIZE cType )
		{ ClrManInAStarAtr( nMapWidth * nY + nX, cType ); }
	void ClrManInAStarAtr( int, BODYSIZE );

	int FindPath( int, int, int, int, STEPDATA *, int );
};

const int NO_MAN			= 0;
const int HAS_MAN			= 1;

const int E_TO_S			= 0;
const int S_TO_E			= 0x10;

const int NOCHECKFRONT		= 0x1000;
const int CONTINUESEARCH	= 0x2000;

const int NOFOUND			= 1;
const int NOPATH			= 2;
const int HAVEPATH			= 4;
const int ATTARGET			= 8;

const int TARGETHASMAN		= 0x10;
const int TARGETNOPATH		= 0x20;
const int TARGETCLOSE		= 0x40;
const int SOURCECLOSE		= 0x80;
const int UNWALKABLE		= TARGETHASMAN | TARGETNOPATH | TARGETCLOSE | SOURCECLOSE;

const int NOENOUGHSTEP		= 0x200;

const int RECORDPATH		= 0x1000;
const int SHARELAST			= 0x4000;
const int MAXSTEP			= 0x8000;

#endif
