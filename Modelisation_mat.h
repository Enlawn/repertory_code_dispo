#pragma once
#include "Eigen/Dense"

#include <iostream>

#include "json.hpp"

#include <fstream>
#include <filesystem>
#include <string>

#include <vector>
class Modelisation_mat
{
public:
	// constructeur et destructeur
	Modelisation_mat(std::filesystem::path path);
	~Modelisation_mat() = default;

	// getteurs
	double	get_raolao() const;
	double	get_crancaud() const;
	double	get_dsp() const;
	double	get_dsd() const;
	double	get__Ipsxy() const;
	double	get_rows() const;
	double	get_cols() const;

	Eigen::Matrix3d get_K() const;
	Eigen::Vector3d get_t() const;
	Eigen::Matrix3d get_R() const;
	Eigen::Matrix<double, 3, 4> get_P() const;

	//fonction de calcul des matrices
	void intrinseque_calc()	;
	void rotation_calc()	;
	void translation_calc()	;
	void Projection()		;

	//signalement modification pour le BA
	bool R_change;
	bool t_change;
	bool K_change;

	//setteurs qui devront être implémenter de sorte à prendre en compte els modifications apportés par le BA !!
	void	set_raolao()		;
	void	set_crancaud()		;
	void	set_dsp()			;
	void	set_dsd()			;
	void	set__Ipsxy()		;
	void	set_rows()			;
	void	set_cols()			;

private:

	// paramètres physiques
	double	_RAO_LAO		;
	double	_CRAN_CAUD		;
	double	_Dsp			;
	double	_Dsd			;
	double	_Ipsxy			;
	double	_rows			;
	double	_cols			;

	//stockage des matrice
	Eigen::Matrix3d _K;
	Eigen::Vector3d _t;
	Eigen::Matrix3d _R;
	Eigen::Matrix<double,3,4> _P;

};

