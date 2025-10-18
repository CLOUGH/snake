#include "Vector.h"

std::ostream & operator<<(std::ostream & out, const Vector & vectr){
	out << "x =" << vectr.x << ", xDir=" << vectr.xDir <<", y="<<vectr.y<<", yDir="<<vectr.yDir;
	return out;
}