#pragma once
#ifdef _DEBUG
	#define LIB_NAME      "CG Course Engine G14 v0.1a (debug)"  
#else
	#define LIB_NAME      "CG Course Engine G14 v0.1a" 
#endif
#define LIB_VERSION   10                         

#ifdef _WINDOWS
	#ifdef ENGINE_EXPORTS
		#define ENG_API __declspec(dllexport)
	#else
		#define ENG_API __declspec(dllimport)
#endif      

#pragma warning(disable : 4251) 
#else 
#define ENG_API
#endif