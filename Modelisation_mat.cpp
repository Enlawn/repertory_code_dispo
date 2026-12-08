#include "Modelisation_mat.h"


const double pi{ std::acos(-1) };

Modelisation_mat::Modelisation_mat(std::filesystem::path path) {

	std::ifstream params_view(path);
	// double _RAO_LAO, double _CRAN_CAUD, double _Dsp, double _Dsd, double _Ipsxy, double _rows, double _cols

	if (!params_view.is_open()) {
		std::cerr << "Erreur : Impossible d'ouvrir le fichier à l'emplacement : " << path << std::endl;
	}
	nlohmann::json params = nlohmann::json::parse(params_view);
	params_view.close();


std::string a = params["PositionerPrimaryAngle"]	;
std::string b = params["PositionerSecondaryAngle"]	;
std::string c = params["DistanceSourceToPatient"]	;
std::string d = params["DistanceSourceToDetector"]	;
std::string e = params["ImagerPixelSpacingX"]		;
std::string f = params["Rows"]						;
std::string g = params["Columns"]					;
// oui il était possible de tout faire en une seule ligne avec : 
// _CRAN_CAUD = std::stod(params["PositionerSecondaryAngle"].get<std::string>()); mais trouvé avec ia du coup pas utilisé !

	_RAO_LAO	= std::stod(a);
	_CRAN_CAUD	= std::stod(b);
	_Dsp		= std::stod(c);
	_Dsd		= std::stod(d);
	_Ipsxy		= std::stod(e);
	_rows		= std::stod(f);
	_cols		= std::stod(g);

	this->Modelisation_mat::intrinseque_calc()	;
	this->Modelisation_mat::translation_calc()	;
	this->Modelisation_mat::rotation_calc()		;
	this->Modelisation_mat::Projection()		;
}

void Modelisation_mat::intrinseque_calc() {

	double fx(0.0), fy(0.0);
	double cx(0.0), cy(0.0);

	fx = _Dsd / _Ipsxy;
	fy = _Dsd / _Ipsxy;

	cy = _rows / 2.;
	cx = _cols / 2.;

	_K <<	fx	,0.	,cx	,
			0.	,fy	,cy	,
			0.	,0.	,1.	;
}

void Modelisation_mat::translation_calc() {

	//_t << 0, 0, _Dsp;

	Eigen::Translation3d t(0.0, 0.0, _Dsp);
	_t = t.vector();
}

void Modelisation_mat::rotation_calc() {

	auto q1 = Eigen::Quaterniond(Eigen::AngleAxisd(-_RAO_LAO * pi / 180., Eigen::Vector3d::UnitY()));
	auto q2 = Eigen::Quaterniond(Eigen::AngleAxisd(-_CRAN_CAUD * pi / 180., Eigen::Vector3d::UnitX()));
	_R = (q2 * q1).matrix();
	//La matrice _R est la matrice de passage du repère du plan image au repère monde (_R.transpose() est la matrice de passage du repère monde au repère du plan image)
}

void Modelisation_mat::Projection() {
	Eigen::Matrix<double, 3, 4> extrinseque;
	extrinseque << _R, _t;

	_P = _K*extrinseque;

	// améliorable avec la classe Eigen::Transform / Eigen::Afinne3d  ??
}


double	Modelisation_mat::get_raolao() const {
	return _RAO_LAO
		;
}
double	Modelisation_mat::get_crancaud() const { 
	return _CRAN_CAUD
		;
}
double	Modelisation_mat::get_dsp() const {
	return _Dsp
		;
}
double	Modelisation_mat::get_dsd() const {
	return _Dsd
		;
}
double	Modelisation_mat::get__Ipsxy() const {
	return _Ipsxy
		;
}
double	Modelisation_mat::get_rows() const {
	return _rows
		;
}
double	Modelisation_mat::get_cols() const {
	return _cols
		;
}

Eigen::Matrix3d Modelisation_mat::get_K() const {
	return _K
		;
}
Eigen::Vector3d Modelisation_mat::get_t() const{
	return _t
		;
}
Eigen::Matrix3d Modelisation_mat::get_R() const{
	return _R
		;
}
Eigen::Matrix<double, 3, 4> Modelisation_mat::get_P() const{
	return _P
		;
}

