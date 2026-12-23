#include "CvGameCoreDLL.h"

using namespace boost::python;


//
// published python interface for CvRandom
//
void CyRandomPythonInterface()
{
	printToConsole("Python Extension Module - CyRandomPythonInterface\n");

	python::class_<CvRandom>("CyRandom")
		// openciv4: two arguments, as the overloads above ask for (get has two more, with defaults)
		.def("get", +[](CvRandom& kRand, int iNum, char const* szLog) { return kRand.get(iNum, szLog); }, "returns a random number")
		// kekm.27:
		.def("getSeed", &CvRandom::getSeed,  "int () current seed")
		.def("init", &CvRandom::init, "void (unsigned long int ulSeed)")
		;
}
