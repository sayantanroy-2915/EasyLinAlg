#include<iostream>
#include<cstdio>
#include<cmath>
#include<random>
#include<vector>
#include<cassert>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include<windows.h>
#endif

#include"easylinalg.hpp"

#ifndef ASSERT
#define ASSERT(cond, action) do { if (!(cond)) { action; assert(cond); } } while (false);
#endif

static void ensure_UTF8() {
	#ifdef _WIN32
	static const bool initialized = []() {
		return SetConsoleOutputCP(CP_UTF8) != 0;
	}();
#endif
}

static std::mt19937& rng() {
	static std::mt19937 gen{std::random_device{}()};
	return gen;
}

/*
* ==========================================
*					MATRIX
* ==========================================
*/

Matrix::Matrix() : rows(0), cols(0), elements(0), mat(nullptr) {}

Matrix::Matrix(dim_t row, dim_t col, Initialize rule, float a, float b) :
	rows(row), cols(col), elements(rows * cols),
	mat(new float[elements]()) {
		if (rule == Initialize::ONES) {
			for (dim_t i = 0; i < elements; i++)
				set(i, 1.0f);
		}
		else if (rule == Initialize::IDENTITY) {
			ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
			for (dim_t i = 0; i < rows; i++)
				set(i, i, 1.0f);
		}
		else if (rule == Initialize::UNIFORM) {
			std::uniform_real_distribution<float> dist(a, b);
			for (dim_t i = 0; i < elements; i++)
				set(i, dist(rng()));
		}
		else if (rule == Initialize::NORMAL) {
			std::normal_distribution<float> dist(a, b);
			for (dim_t i = 0; i < elements; i++)
				set(i, dist(rng()));
		}
}

Matrix::Matrix(const dim_t size, Initialize rule, float a, float b) : Matrix(size, size, rule, a, b) {}

Matrix::Matrix(const Matrix &m) :
	rows(m.rows), cols(m.cols), elements(rows * cols),	mat(new float[elements]) {
	for (dim_t i = 0; i < elements; i++)
		set(i, m.get(i));
}

Matrix::Matrix(Matrix &&m) noexcept :
	rows(m.rows), cols(m.cols), elements(m.elements), mat(m.mat) {
	m.rows = m.cols = m.elements = 0;
	m.mat = nullptr;
}

void swap(Matrix &a, Matrix &b) noexcept {
	std::swap(a.rows, b.rows);
	std::swap(a.cols, b.cols);
	std::swap(a.elements, b.elements);
	std::swap(a.mat, b.mat);
}

Matrix& Matrix::operator=(Matrix m) {
	swap(*this, m);
	return *this;
}

Matrix::~Matrix() {
	delete[] mat;
}

Matrix::Matrix(std::initializer_list<std::initializer_list<float>> array) :
	rows(array.size()),
	cols(array.begin()->size()),
	elements(rows * cols),
	mat(new float[elements]) {
	dim_t i = 0;
	for (const auto& row: array)
		for (float value: row)
			set(i++, value);
}

Matrix::Matrix(const std::vector<std::vector<float>>& vec) :
	rows(vec.size()),
	cols(vec.at(0).size()), 
	elements(rows * cols),
	mat(new float[elements]) {
	dim_t i = 0;
	for (const auto& row : vec)
		for (float value : row)
			set(i++, value);
}

std::vector<std::vector<float>> Matrix::toStdVectorRows() {
	std::vector<std::vector<float>> vec;
	for (dim_t i0 = 0; i0 < rows; i0++) {
		std::vector<float> row;
		for (dim_t i1 = 0; i1 < cols; i1++)
			row.push_back(get(i0, i1));
		vec.push_back(row);
	}
	return vec;
}

std::vector<std::vector<float>> Matrix::toStdVectorColumns() {
	std::vector<std::vector<float>> vec;
	for (dim_t i0 = 0; i0 < cols; i0++) {
		std::vector<float> col;
		for (dim_t i1 = 0; i1 < rows; i1++)
			col.push_back(get(i1, i0));
		vec.push_back(col);
	}
	return vec;
}

dim_t Matrix::nRows() {
	return rows;
}

dim_t Matrix::nCols() {
	return cols;
}

dim_t Matrix::len() const {
	return elements;
}

float Matrix::get(dim_t i) const {
	return mat[i];
}

void Matrix::set(dim_t i, float value) {
	mat[i] = value;
}

float Matrix::get(const dim_t r, const dim_t c) const {
	ASSERT((r < rows && c < cols), std::cerr << "Index out of bounds (" << r << ", " << c << ") (" << rows << ", " << cols << ")\n");
	return mat[r * cols + c];
}

void Matrix::set(const dim_t r, const dim_t c, const float value) {
	ASSERT((r < rows && c < cols), std::cerr << "Index out of bounds (" << r << ", " << c << ") (" << rows << ", " << cols << ")\n");
	mat[r * cols + c] = value;
}

Vector Matrix::getRow(const dim_t i) const {
	ASSERT((i < rows), std::cerr << "Index out of bounds (" << i << ", "<< rows << ")\n");
	Vector v(cols);
	for (dim_t i0 = 0; i0 < cols; i0++)
		v.set(i0, get(i, i0));
	return v;
}

void Matrix::setRow(const dim_t i, const Vector& v) {
	ASSERT((i < rows), std::cerr << "Index out of bounds (" << i << ", "<< rows << ")\n");
	ASSERT((v.len() == cols), std::cerr << "Vector length doesn\t match no. of columns (" << v.len() << ", "<< cols << ")\n");
	for (dim_t i0 = 0; i0 < cols; i0++)
		set(i, i0, v.get(i0));
}

Vector Matrix::getColumn(const dim_t i) const {
	ASSERT((i < cols), std::cerr << "Index out of bounds (" << i << ", "<< cols << ")\n");
	Vector v(rows);
	for (dim_t i0 = 0; i0 < rows; i0++)
		v.set(i0, get(i0, i));
	return v;
}

void Matrix::setColumn(const dim_t i, const Vector& v) {
	ASSERT((i < cols), std::cerr << "Index out of bounds (" << i << ", "<< cols << ")\n");
	ASSERT((v.len() == rows), std::cerr << "Vector length doesn\t match no. of rows (" << v.len() << ", "<< rows << ")\n");
	for (dim_t i0 = 0; i0 < rows; i0++)
		set(i0, i, v.get(i0));
}

Matrix Matrix::getSubMatrix(const dim_t r0, const dim_t c0, const dim_t r1, const dim_t c1) const {
	ASSERT(0 <= r0 && r0 < r1 && r1 <= rows && 0 <= c0 && c0 < c1 && c1 <= cols, std::cerr << "Parameters unsuitable\n");
	Matrix m(r1 - r0, c1 - c0);
	dim_t i = 0;
	for (dim_t i0 = r0; i0 < r1; i0++)
		for (dim_t i1 = c0; i1 < c1; i1++)
			m.set(i++, get(i0, i1));
	return m;
}

void Matrix::setSubMatrix(const dim_t r0, const dim_t c0, const Matrix &m) {
	dim_t m_rows = m.rows;
	dim_t m_cols = m.cols;
	ASSERT(0 <= r0 && 0 <= c0 && r0 + m_rows <= rows && c0 + m_cols <= cols, std::cerr << "Parameters unsuitable\n");
	dim_t i = 0;
	for (dim_t i0 = 0; i0 < m_rows; i0++)
		for (dim_t i1 = 0; i1 < m_cols; i1++)
			set(r0 + i0, c0 + i1, m.get(i0, i1));
}

void Matrix::print() const {
	ensure_UTF8();
	for (dim_t i0 = 0; i0 < rows; i0++) {
		std::cout << "\t" << (char*)((i0==0)?"\u250C":((i0==rows-1)?"\u2514":"\u2502"));
		for (dim_t i1 = 0; i1 < cols; i1++)
			std::printf("%10g", get(i0, i1));
		std::cout << "\t" << (char*)((i0==0)?"\u2510":((i0==rows-1)?"\u2518":"\u2502")) << "\n";
	}
}

bool Matrix::operator==(const Matrix &m) const {
	if (rows != m.rows || cols != m.cols)
		return false;
	for (dim_t i = 0; i < elements;	i++) {
		float diff = abs(get(i) - m.get(i));
		if (diff > 1e-5)	// Difference high i.e. they're not equal
			return false;
	}
	return true;
}

Matrix Matrix::operator+(const Matrix &m) const {
	dim_t m_rows = m.rows;
	dim_t m_cols = m.cols;
	ASSERT((rows == m_rows && cols == m_cols), std::cerr << "Orders of matrices do not match (" << rows << ", " << cols << ") (" << m_rows << ", " << m_cols << ")\n");
	Matrix c = Matrix(rows, cols);
	for (dim_t i = 0; i < elements; i++)
			c.set(i, get(i) + m.get(i));
	return c;
}

Matrix Matrix::operator^(const Matrix &m) const {
	dim_t m_rows = m.rows;
	dim_t m_cols = m.cols;
	ASSERT((rows == m_rows && cols == m_cols), std::cerr << "Orders of matrices do not match (" << rows << ", " << cols << ") (" << m_rows << ", " << m_cols << ")\n");
	Matrix c = Matrix(rows, cols);
	for (dim_t i = 0; i < elements; i++)
		c.set(i, get(i) * m.get(i));
	return c;
}

Matrix Matrix::operator*(const float s) const {
	Matrix b(rows, cols);
	for (dim_t i = 0; i < elements; i++)
		b.set(i, s * get(i));
	return b;
}

Matrix operator*(const float s, const Matrix &m) {
	return m * s;
}

Matrix Matrix::operator-() const {
	return -1 * (*this);
}

Matrix Matrix::operator-(const Matrix &m) const {
	return (*this) + -m;
}

Matrix Matrix::operator*(const Matrix &m) const {
	dim_t m_rows = m.rows;
	dim_t m_cols = m.cols;
	ASSERT((cols == m_rows), std::cerr << "No. of columns in 1st matrix != No. of rows in 2nd matrix (" << rows << ", " << cols << ") (" << m_rows << ", " << m_cols << ")\n");
	Matrix c(rows, m_cols);
	for (dim_t i0 = 0; i0 < rows; i0++)
		for (dim_t i1 = 0; i1 < m_cols; i1++) {
			c.set(i0, i1, 0);
			for (dim_t i2 = 0; i2 < cols; i2++)
				c.set(i0, i1, c.get(i0, i1) + get(i0, i2) * m.get(i2, i1));
		}
	return c;
}

Matrix Matrix::operator/(const Matrix &m) const {
	dim_t m_rows = m.rows;
	dim_t m_cols = m.cols;
	ASSERT((rows == m_rows && cols == m_cols), std::cerr << "Orders of matrices do not match (" << rows << ", " << cols << ") (" << m_rows << ", " << m_cols << ")\n");
	Matrix c(rows, cols);
	for (dim_t i = 0; i < elements; i++) {
		float d = m.get(i);
		assert(d != 0.0);
		c.set(i, get(i) / d);
	}
	return c;
}

Matrix Matrix::operator/(const float s) {
	assert(s != 0.0);
	Matrix b(rows, cols);
	for (dim_t i = 0; i < elements; i++)
		b.set(i, get(i) / s);
	return b;
}

Matrix operator/(const float s, const Matrix &m) {
	Matrix b(m.rows, m.cols);
	for (dim_t i = 0; i < m.elements; i++) {
		float d = m.get(i);
		assert(d != 0.0);
		b.set(i, s / d);
	}
	return b;
}

Matrix Matrix::operator^(const int s) const {
	ASSERT((rows == cols), std::cerr << "Not a square matrix (" << rows << ", " << cols << ")\n");
	if (s < 0)
		return inv() ^ (-s);
	Matrix c(rows, cols, Initialize::IDENTITY);
	for (int i = 1; i <= s; i++)
		c = c * (*this);
	return c;
}

Matrix Matrix::operator~() const {
	Matrix m(cols, rows);
	for (dim_t i0 = 0; i0 < rows; i0++)
		for (dim_t i1 = 0; i1 < cols; i1++)
			m.set(i1, i0, get(i0, i1));
	return m;
}

Matrix Matrix::T() const {
	return (~(*this));
}

Matrix Matrix::transpose() const {
	return (~(*this));
}

Matrix Matrix::apply(const std::function<float(float)>& func) const {
	Matrix m(rows, cols);
	for (dim_t i = 0; i < elements; i++)
		m.set(i, func(get(i)));
	return m;
}

Matrix Matrix::rowWise(const std::function<Vector(Vector)>& func, std::optional<dim_t> cols_) const {
	dim_t cols__ = cols_.value_or(cols);
	Matrix m(rows, cols__);
	for (dim_t i = 0; i < rows; i++) {
		Vector v = func(getRow(i));
		ASSERT(v.len() == cols__, std::cerr << "Vector length "<< v.len() <<" doesn\'t match column length "<< cols__ <<"\n");
		m.setRow(i, v);
	}
	return m;
}

Matrix Matrix::columnWise(const std::function<Vector(Vector)>& func, std::optional<dim_t> rows_) const {
	dim_t rows__ = rows_.value_or(rows);
	Matrix m(rows__, cols);
	for (dim_t i = 0; i < cols; i++) {
		Vector v = func(getColumn(i));
		ASSERT(v.len() == rows__, std::cerr << "Vector length "<< v.len() <<" doesn\'t match row length "<< rows__ <<"\n");
		m.setColumn(i, v);
	}
	return m;
}

float Matrix::minor(dim_t row_, dim_t col_) const {
	Matrix m(rows - 1, cols - 1);
	dim_t i = 0;
	for (dim_t i0 = 0; i0 < rows; i0++) {
		if (i0 == row_)
			continue;
		for (dim_t i1 = 0; i1 < cols; i1++) {
			if (i1 == col_)
				continue;
			m.set(i++, get(i0, i1));
		}
	}
	float d = m.det();
	return d;
}

float Matrix::det() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	if (elements == 1)
		return mat[0];
	else if (elements == 4)
		return mat[0] * mat[3] - mat[1] * mat[2];
	else {
		float s = 0.0f;
		for (dim_t i = 0; i < cols; i++)
			s += (i % 2 == 0 ? 1 : -1) * get(0, i) * minor(0, i);
		return s;
	}
}

float Matrix::determinant() const {
	return det();
}

Matrix Matrix::inv() const {
	float d = det();
	ASSERT(d != 0.0f, std::cerr << "Singular matrix. Inverse doesn't exist.\n");
	Matrix m(rows, cols);
	for (dim_t i0 = 0; i0 < rows; i0++)
		for (dim_t i1 = 0; i1 < cols; i1++)
			m.set(i1, i0, (((i0 + i1) % 2 == 0 ? 1 : -1) * minor(i0, i1)) / d);
	return m;
}

Matrix Matrix::inverse() const {
	return inv();
}

bool Matrix::isSymmetric() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	for (dim_t i0 = 1; i0 < rows; i0++)
		for (dim_t i1 = 0; i1 < i0; i1++)
			if (get(i0, i1) != get(i1, i0))
				return false;
	return true;
}

bool Matrix::isOrthogonal() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	Matrix At_A = (~(*this)) * (*this);
	return At_A == Matrix(rows, Initialize::IDENTITY);
}

float Matrix::trace() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	float s = 0.0f;
	for (dim_t i = 0; i < rows; i++)
		s += get(i, i);
	return s;
}

Matrix Matrix::REF() const {
	float pivot = 0.0f;
	dim_t pivot_r = rows, pivot_c = cols;
	for (dim_t i0 = 0; i0 < cols; i0++) {
		for (dim_t i1 = 0; i1 < rows; i1++) {
			float p = get(i1, i0);
			if (p != 0.0f) {
				pivot = p;
				pivot_c = i0;
				pivot_r = i1;
				break;
			}
		}
		if (pivot != 0.0f)
			break;
	}
	if (pivot == 0.0f)	// If pivot not found, then it's likely a zero matrix
		return Matrix(*this);
	Matrix op(rows, Initialize::IDENTITY);
	if (pivot_r != 0) {
		op.set(0, 0, 0);
		op.set(0, pivot_r, 1.0f / pivot);
		op.set(pivot_r, 0, 1);
		op.set(pivot_r, pivot_r, 0);
	}
	else
		op.set(0, 0, 1.0f / pivot);
	for (dim_t i = 1; i < rows; i++) {
		if (i == pivot_r)
			continue;
		op.set(i, pivot_r, -get(i, pivot_c) / pivot);
	}
	Matrix m = op * (*this);
	if (rows > 1 && cols > 1)
		m.setSubMatrix(1, 1, m.getSubMatrix(1, 1, rows, cols).REF());
	return m;
}

Matrix Matrix::RREF(bool inREF) const {
	Matrix m = inREF?(*this):REF();
	for (dim_t i0 = std::min(m.rows - 1, m.cols - 1); i0 > 0; i0--) {
		dim_t p = i0;
		for (; p < m.cols && m.get(i0, p) == 0; p++);
		if (p == m.cols)
			continue;
		Matrix op(m.rows, Initialize::IDENTITY);
		for (dim_t i1 = i0; i1 > 0; i1--)
			op.set(i1 - 1, i0, -m.get(i1 - 1, p));
		m = op * m;
	}
	return m;
}

dim_t Matrix::rank(bool inREF) const {
	Matrix m = inREF?(*this):REF();
	for (dim_t i0 = std::min(m.rows - 1, m.cols - 1); i0 >= 0 && i0 < m.rows; i0--) {
		for (dim_t i1 = i0; i1 < m.cols; i1++) {
			if (m.get(i0, i1) != 0)
				return i0 + 1;
		}
	}
	return 0;
}

Matrix *Matrix::decomposeLU() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	Matrix U = REF();
	Matrix L = (*this) * U.inv();
	return new Matrix[]{L, U};
}

Matrix *Matrix::decomposeQR() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	Matrix R(*this);
	Matrix G(rows, Initialize::IDENTITY);
	for (dim_t i0 = 0; i0 < cols - 1; i0++)
		for (dim_t i1 = i0 + 1; i1 < rows; i1++) {
			float a = R.get(i0, i0), b = R.get(i1, i0);
			float r = std::sqrt(a * a + b * b);
			float c = a / r, s = -b / r;
			for (dim_t i2 = 0; i2 < rows; i2++) {	// since rows == cols
				float i_ = R.get(i0, i2), j_ = R.get(i1, i2);
				R.set(i0, i2, i_ * c - j_ * s);
				R.set(i1, i2, i_ * s + j_ * c);
				i_ = G.get(i2, i0), j_ = G.get(i2, i1);
				G.set(i2, i0, i_ * c - j_ * s);
				G.set(i2, i1, i_ * s + j_ * c);
			}
		}
	for (dim_t i0 = 1; i0 < rows; i0++)
		for (dim_t i1 = 0; i1 < i0; i1++)
			R.set(i0, i1, 0.0f);
	return new Matrix[]{G, R};
}

float* Matrix::eigenvalues() const {
	ASSERT(rows == cols, std::cerr << "Not a square matrix\n");
	Matrix A(*this), *QR;
	bool converged = false;
	while (!converged) {
		QR = A.decomposeQR();
		A = QR[1] * QR[0];	// R * Q
		converged = true;
		for (dim_t i0 = 1; i0 < rows; i0++)
			for (dim_t i1 = 0; i1 < i0; i1++)
				if (std::abs(A.get(i0, i1)) > 1e-5)
					converged = false;
	}
	float *values = new float[rows];
	for (dim_t i = 1; i < rows; i++)
		values[i] = A.get(i, i);
	return values;
}

Matrix Matrix::cov(bool sample) const {
	ASSERT(sample && rows < 2, std::cerr << "Not enough data for sample covariance");
	return (1.0f / (rows - sample ? 1 : 0)) * (~(*this)) * (*this);
}

Matrix Matrix::covariance(bool sample) const {
	return cov(sample);
}

/*
* ==========================================
*					VECTOR
* ==========================================
*/

Vector::Vector() : Matrix() {}

Vector::Vector(dim_t size, Initialize rule, float a, float b) : Matrix(size, 1, rule, a, b) {}

Vector::Vector(const Matrix& m) {
	rows = elements = m.elements;
	cols = 1;
	mat = new float[elements];
	for (dim_t i = 0; i < elements; i++)
		set(i, m.get(i));
}

Vector::Vector(std::initializer_list<float> array) : Matrix(array.size(), 1) {
	dim_t i = 0;
	for (const auto& value: array)
		set(i++, value);
}

Vector::Vector(const std::vector<float>& vec): Matrix(vec.size(), 1) {
	dim_t i = 0;
	for (float value: vec)
		set(i++, value);
}

std::vector<float> Vector::toStdVector() {
	std::vector<float> vec;
	for (dim_t i = 0; i < elements; i++)
		vec.push_back(get(i));
	return vec;
}

dim_t Vector::len() const {
	return elements;
}

float Vector::get(dim_t i) const {
	ASSERT((i < elements), std::cerr << i << " " << elements << "\n");
	return Matrix::get(i);
}

void Vector::set(dim_t i, float value) {
	Matrix::set(i, value);
}

void Vector::print() const {
	std::cout << "\t[";
	for (dim_t i = 0; i < elements; i++)
		std::printf("%10g", get(i));
	std::cout << "\t]\n";
}

float Vector::sum() const {
	float s = 0.0f;
	for (dim_t i = 0; i < elements; i++)
		s += get(i);
	return s;
}

float Vector::operator*(const Vector &v) const {
	return ((Vector)((*this) ^ v)).sum();
}

Matrix Vector::operator~() const {
	Matrix m(1, elements);
	m.setRow(0, *this);
	return m;
}

Matrix Vector::T() const {
	return (~(*this));
}

Matrix Vector::transpose() const {
	return (~(*this));
}

float Vector::norm() const {
	float s = 0.0f;
	for (dim_t i = 0; i < elements; i++)
		s += powf(get(i), 2);
	return sqrtf(s);
}

Vector Vector::normalised() const {
	Vector v(elements);
	float n = norm();
	for (dim_t i = 0; i < elements; i++)
		v.set(i, get(i) / n);
	return v;
}

void Vector::normalise() {
	float n = norm();
	for (dim_t i = 0; i < elements; i++)
		set(i, get(i) / n);
}