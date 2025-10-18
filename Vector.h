#ifndef _VECTOR_
#define _VECTOR_
#include <ostream>
struct Vector 
{
	float x;
	float y;
	short xDir;
	short yDir;
};
std::ostream & operator<<(std::ostream & out, const Vector & vectr);
#endif