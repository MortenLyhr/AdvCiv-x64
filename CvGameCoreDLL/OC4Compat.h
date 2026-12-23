#pragma once
// openciv4: what AdvCiv took from Boost 1.32, 32-bit Windows and VC7.1, for a current compiler and 64 bits
#ifndef OC4_COMPAT_H
#define OC4_COMPAT_H

#include <cstdint>
#include <cstring>
#include <climits>
#include <limits>
#include <boost/static_assert.hpp>
#include <boost/shared_ptr.hpp>

// Boost.Python's headers brought it along
namespace boost
{
	class noncopyable
	{
	protected:
		noncopyable() {}
		~noncopyable() {}
	private:
		noncopyable(noncopyable const&);
		noncopyable const& operator=(noncopyable const&);
	};
}

// Sizes the 32-bit game relied on: pointers are twice as big here, and the engine is compiled for that.
#ifdef _WIN64
	#define OC4_STATIC_ASSERT_32(...)
#elif defined(__LP64__)
	#define OC4_STATIC_ASSERT_32(...)
#else
	#define OC4_STATIC_ASSERT_32(...) BOOST_STATIC_ASSERT((__VA_ARGS__))
#endif

/*	std::sort and std::partial_sort leave the order of equal elements to the
	library, so macOS and Windows would play different games. std::stable_sort
	instead everywhere, and this for std::partial_sort. (Our choice.) */
#include <algorithm>
template<class It>
void OC4_partial_sort(It first, It, It last)
{
	std::stable_sort(first, last);
}
template<class It, class Less>
void OC4_partial_sort(It first, It, It last, Less less)
{
	std::stable_sort(first, last, less);
}

/*	For an inline function whose SDK name goes to an ...External function with other
	behaviour (OC4Exports.cpp): never emitted, so that the names cannot meet. */
#ifdef _WIN32
	#define OC4_ALWAYS_INLINE
#else
	#define OC4_ALWAYS_INLINE __attribute__((always_inline))
#endif

#ifndef ARRAYSIZE
	#define ARRAYSIZE(a) (sizeof(a) / sizeof((a)[0]))
#endif
#ifndef ZeroMemory
	#define ZeroMemory(p, n) std::memset((p), 0, (n))
#endif
#ifndef TEXT
	#define TEXT(s) s
#endif

#ifndef _WIN32
// As documented for WinBase.h: 64-bit product, rounded to nearest (half away from zero), -1 on failure.
inline int MulDiv(int iNumber, int iNumerator, int iDenominator)
{
	if (iDenominator == 0)
		return -1;
	long long lNum = (long long)iNumber * iNumerator;
	long long lDen = iDenominator;
	if (lDen < 0)
	{
		lNum = -lNum;
		lDen = -lDen;
	}
	long long const lResult = (lNum >= 0 ? (lNum + lDen / 2) / lDen : -((-lNum + lDen / 2) / lDen));
	if (lResult > INT_MAX || lResult < -INT_MAX)
		return -1;
	return (int)lResult;
}
#endif

#endif
