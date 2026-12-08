#include "Vue.h"

//façon "élégante" de coder la classe composite
Vue::Vue(std::filesystem::path path)
	: _a(path) {}

// la classe est responsable de sa propre modelisation mathématique.


Eigen::Matrix3d Vue::get_Kintrin() const
{
	return	_a.get_K();
}
Eigen::Vector3d Vue::get_treansla() const{ return	_a.get_t(); }
Eigen::Matrix3d Vue::get_Rotat() const{ return	_a.get_R(); }
Eigen::Matrix<double, 3, 4> Vue::get_Projec() const{ return	_a.get_P(); }