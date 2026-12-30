#pragma once
#ifndef EASYLINALG_H
#define EASYLINALG_H

#include<functional>
#include<cstdint>
#include<vector>
#include <optional>

typedef uint32_t dim_t;

/**
 * @brief Methods to initialize a matrix \n
 * 
 */
enum class Initialize {
	ZEROS, ONES, IDENTITY, UNIFORM, NORMAL
};

class Vector;

/**
 * @brief The `Matrix` class. Each element is of `float` type.
 * 
 */
class Matrix {
	friend class Vector;

private:
	dim_t rows, cols, elements;
	float *mat;
	dim_t len() const;
	float get(const dim_t i) const;
	void set(const dim_t i, const float value);
	// Swap helper
	friend void swap(Matrix& a, Matrix& b) noexcept;
	// Minor
	float minor(dim_t row, dim_t col) const;

public:
	/**
	 * @brief Create a new empty Matrix object
	 */
	Matrix();

	/**
	 * @brief Create a new Matrix object
	 * 
	 * @param row Number of rows
	 * @param col Number of columns
	 * @param rule (optional) Initialization rule. Default `Initialize::ZEROS`
	 * > [!note]
	 * > `Initialize::ZEROS` -- All elements \f$ 0 \f$ \n
	 * > `Initialize::ONES` -- All elements \f$ 1 \f$ \n
	 * > `Initialize::IDENTITY` -- Identity Matrix \f$ \textit{I}_n \f$ \n
	 * > `Initialize::UNIFORM` -- Elements follow a uniform distribution \f$ \mathcal{U}_{[a,b]} \f$ \n
	 * > `Initialize::NORMAL` -- Elements follow a normal distribution \f$ \mathcal{N}(\mu, \sigma^2) \f$
	 * @param a (optional) \f$ a \f$ for uniform distribution, \f$ \mu \f$ for normal distribution. Default \f$ 0 \f$
	 * @param b (optional) \f$ b \f$ for uniform distribution, \f$ \sigma \f$ for normal distribution. Default \f$ 1 \f$
	 */
	Matrix(const dim_t row, const dim_t col, Initialize rule = Initialize::ZEROS, float a = 0.0f, float b = 1.0f);

	/**
	 * @brief Create a new Square Matrix
	 * 
	 * @param size Number of rows and columns
	 * @param rule (optional) Initialization rule. Default `Initialize::ZEROS` \n Check note at Matrix::Matrix(dim_t, dim_t, Initialize, float, float)
	 * @param a (optional) \f$ a \f$ for uniform distribution, \f$ \mu \f$ for normal distribution. Default \f$ 0 \f$
	 * @param b (optional) \f$ b \f$ for uniform distribution, \f$ \sigma \f$ for normal distribution. Default \f$ 1 \f$
	 */
	Matrix(const dim_t size, Initialize rule = Initialize::ZEROS, float a = 0.0f, float b = 1.0f);

	/**
	 * @brief Construct a new Matrix object from an existing Matrix
	 * 
	 * @param m A Matrix object reference
	 */
	Matrix(const Matrix &m);

	/**
	 * @brief Move constructor for ownership transfer
	 * 
	 * @param m A Matrix object reference
	 */
	Matrix(Matrix &&m) noexcept;

	// Copy-and-swap assignment
	Matrix& operator=(Matrix m);

	// Destructor
	~Matrix();

	/**
	 * @brief Create a new Matrix object using a 2D float array. \n
	 * Used for direct initialization. \n
	 * Every inner array corresponds to a row of the Matrix \n
	 * Example:
	 * ```cpp
	 * Matrix M({{1, 2}, {3, 4}});
	 * ```
	 * The above code would initialize the Matrix as
	 * \f$ M = \begin{bmatrix} 1 & 2 \\ 3 & 4 \end{bmatrix} \f$
	 *
	 * @param array A 2D array to initialize the Matrix
	 */
	Matrix(std::initializer_list<std::initializer_list<float>> array);

	/**
	 * @brief Create a new Matrix object using `std::vector<std::vector<float>>` object
	 * 
	 * @param vec `std::vector<std::vector<float>>` object reference
	 */
	Matrix(const std::vector<std::vector<float>>& vec);

	/**
	 * @brief Convert the Matrix to `std::vector` row-wise
	 * 
	 * @return std::vector<std::vector<float>> 
	 */
	std::vector<std::vector<float>> toStdVectorRows();

	/**
	 * @brief Convert the Matrix to `std::vector` column-wise
	 * 
	 * @return std::vector<std::vector<float>> 
	 */
	std::vector<std::vector<float>> toStdVectorColumns();

	/**
	 * @brief Get number of rows of a Matrix
	 * 
	 * @return dim_t Number of rows
	 */
	dim_t nRows();

	/**
	 * @brief Get number of columns of a Matrix
	 * 
	 * @return dim_t Number of columns
	 */
	dim_t nCols();

	/**
	 * @brief Retrieve an element from the Matrix
	 * 
	 * @param r Row number, 0 indexed
	 * @param c Column number, 0 indexed
	 * @return float Value at \f$ M_{rc} \f$ where \f$ M \f$ is the current Matrix
	 */
	float get(const dim_t r, const dim_t c) const;

	/**
	 * @brief Assign element 
	 * 
	 * @param r Row number, 0 indexed
	 * @param c Column number, 0 indexed
	 * @param value Value to be assigned to \f$ M_{rc} \f$ where \f$ M \f$ is the current Matrix
	 */
	void set(const dim_t r, const dim_t c, const float value);

	/**
	 * @brief Extract \f$ i^{th} \f$ row
	 * 
	 * @param i Row number, 0 indexed
	 * @return Vector \f$ M_{i:} \f$
	 */
	Vector getRow(const dim_t i) const;

	/**
	 * @brief Assign / Replace \f$ i^{th} \f$ row
	 * 
	 * @param i Row number, 0 indexed
	 * @param v Vector To replace \f$ M_{i:} \f$
	 */
	void setRow(const dim_t i, const Vector& v);

	/**
	 * @brief Extract \f$ i^{th} \f$ column
	 * 
	 * @param i Column number, 0 indexed
	 * @return Vector \f$ M_{:i} \f$
	 */
	Vector getColumn(const dim_t i) const;

	/**
	 * @brief Assign / Replace \f$ i^{th} \f$ column
	 * 
	 * @param i Column number, 0 indexed
	 * @param v Vector To replace \f$ M_{:i} \f$
	 */
	void setColumn(const dim_t i, const Vector& v);

	/**
	 * @brief Extract submatrix \f$ M_{[r_0, r_1), [c_0, c_1)} \f$ where \f$ M \f$ is the current Matrix.
	 * 
	 * @param r0 Row starting index, 0 indexed
	 * @param c0 Column starting index, 0 indexed
	 * @param r1 Row ending index + 1, 0 indexed
	 * @param c1 Column ending index + 1, 0 indexed
	 * @return Matrix The submatrix
	 */
	Matrix getSubMatrix(const dim_t r0, const dim_t c0, const dim_t r1, const dim_t c1) const;

	/**
	 * @brief Insert submatrix at \f$ M_{r_0, c_0} \f$ where \f$ M \f$ is the current Matrix.
	 * 
	 * @param r0 Row starting index, 0 indexed
	 * @param c0 Column starting index, 0 indexed
	 * @param m Matrix to be inserted
	 */
	void setSubMatrix(const dim_t r0, const dim_t c0, const Matrix& m);

	/**
	 * @brief Display the Matrix
	 * ```
	 * 	M.print();
	 * ```
	 * If \f$ M = \begin{bmatrix} 1 & 2 & 3 \\ 4 & 5 & 6 \\ 7 & 8 & 9 \end{bmatrix} \f$ then output
	 * ```
	 * 	┌	1	2	3	┐
	 * 	│	4	5	6	│
	 * 	└	7	8	9	┘
	 * ```
	 *
	 */
	void print() const;

	// Equality
	bool operator==(const Matrix &m) const;

	// Matrix addition
	Matrix operator+(const Matrix& m) const;

	// Element wise multiplication
	Matrix operator^(const Matrix& m) const;

	// Matrix and scalar multiplication
	Matrix operator*(const float s) const;

	// Matrix and scalar multiplication
	friend Matrix operator*(const float s, const Matrix& m);

	// Negation
	Matrix operator-() const;

	// Matrix subtraction
	Matrix operator-(const Matrix& m) const;

	// Matrix multiplication
	Matrix operator*(const Matrix& m) const;

	// Element wise division
	Matrix operator/(const Matrix& m) const;

	// Element wise scalar division
	Matrix operator/(const float s);

	// Element wise scalar division
	friend Matrix operator/(const float s, const Matrix& m);

	// Power
	Matrix operator^(const int s) const;

	// Transpose
	Matrix operator~() const;

	/**
	 * @brief Same as `transpose()` \n 
	 * Alternatively, you can use the `~` operator to transpose a matrix. Example: `~A` where `A` is a Matrix
	 * 
	 * @return Matrix
	 */
	Matrix T() const;

	/**
	 * @brief Transpose of a matrix \n
	 * Alternatively, you can use the `~` operator to transpose a matrix. Example: `~A` where `A` is a Matrix \n
	 * Example:
	 * ```
	 * Matrix A({{1, 2}, {3, 4}});
	 * Matrix At1 = ~A;
	 * Matrix At2 = A.T();
	 * Matrix At3 = A.transpose();
	 * ```
	 * The value of `A` is \f$ \begin{bmatrix} 1 & 2 \\ 3 & 4 \end{bmatrix} \f$.
	 * The values of `At1`, `At2`, `At3` are \f$ \begin{bmatrix} 1 & 3 \\ 2 & 4 \end{bmatrix} \f$.
	 *
	 * @return Matrix
	 */
	Matrix transpose() const;

	/**
	 * @brief Apply a function on all the elements and return new matrix. \n
	 * Example:
	 * ```
	 * Matrix A({{1, 2}, {3, 4}});
	 * float square(float x) { return x*x; }
	 * Matrix B = A.apply(square);
	 * ```
	 * In the above example, \f$ B = \begin{bmatrix} 1 & 4 \\ 9 & 16 \end{bmatrix} \f$
	 *
	 * @param func (float) -> float A function that takes a float value and returns a loat value.
	 * @return Matrix
	 */
	Matrix apply(const std::function<float(float)>& func) const;

	/**
	 * @brief Apply row wise operation on each row
	 * 
	 * @param func (Vector) -> Vector
	 * @param cols_ (optional) The number of columns in the new Matrix, or the number of elements in the new Vector. Default, number of columns in existing Matrix
	 * @return Matrix After performing the operation
	 */
	Matrix rowWise(const std::function<Vector(Vector)>& func, std::optional<dim_t> cols_ = std::nullopt) const;

	/**
	 * @brief Apply column wise operation on each column
	 * 
	 * @param func (Vector) -> Vector
	 * @param rows_ (optional) The number of rows in the new Matrix, or the number of elements in the new Vector. Default, number of rows in existing Matrix
	 * @return Matrix After performing the operation
	 */
	Matrix columnWise(const std::function<Vector(Vector)>& func, std::optional<dim_t> rows_ = std::nullopt) const;

	/**
	 * @brief Same as determinant()
	 * 
	 * @return float 
	 */
	float det() const;
	
	/**
	 * @brief Compute determinant \f$ |M| \f$ of Matrix \f$ M_{n \times m} \f$
	 * 
	 * @return float 
	 */
	float determinant() const;

	/**
	 * @brief same as `inverse()`
	 * 
	 * @return Matrix 
	 */
	Matrix inv() const;

	/**
	 * @brief Compute the inverse \f$ M^{-1} \f$ of a non-singular matrix \f$ M \f$ \n
	 * Example:
	 * ```
	 * Matrix A({{1, 2}, {3, 4}})
	 * Matrix Ainv1 = A ^ (-1);
	 * Matrix Ainv2 = A.inv();
	 * Matrix Ainv3 = A.inverse();
	 * ```
	 * The value of `A` is \f$ \begin{bmatrix} 1 & 2 \\ 3 & 4 \end{bmatrix} \f$
	 * The values of `Ainv1`, `Ainv2`, `Ainv3` are \f$ \begin{bmatrix} -2 & 1 \\ 1.5 & -0.5 \end{bmatrix} \f$ \n 
	 * > [!warning]
	 * > Do not use `1/A` for inverse. It will end up with \f$ \big[ \frac{1}{a_{ij}} \big] \f$.
	 *
	 * @return Matrix
	 */
	Matrix inverse() const;

	/**
	 * @brief Checks if a matrix is symmetric \n
	 * A matrix \f$ M \f$ is symmetric if \f$ M = M^T \f$
	 * 
	 * @return bool
	 */
	bool isSymmetric() const;

	/**
	 * @brief Check if a matrix is orthogonal \n 
	 * A matrix \f$ M \f$ is orthogonal if \f$ M^T \times M = I \f$
	 * 
	 * @return bool  
	 */
	bool isOrthogonal() const;

	/**
	 * @brief Trace (sum of diagonal elements) of a Matrix
	 * 
	 * @return float 
	 */
	float trace() const;

	/**
	 * @brief Row-echelon form
	 * 
	 * @return Matrix 
	 */
	Matrix REF() const;

	/**
	 * @brief Reduced row-echelon form
	 * 
	 * @param inREF Specify whether the matrix is in row-echelon form. Default `false`
	 * @return Matrix 
	 */
	Matrix RREF(bool inREF = false) const;

	/**
	 * @brief Calculate the rank of a matrix
	 * Rank: The number of linearly independent vectors
	 * 
	 * @param inREF Specify whether the matrix is in row-echelon form. Default `false`
	 * @return dim_t 
	 */
	dim_t rank(bool inREF = false) const;

	/**
	 * @brief Decompose a matrix into two components L and U where \n
	 * L: Lower triangular matrix \n
	 * R: Upper triangular matrix
	 * 
	 * > [!warning]
	 * > This function needs a correction, don't use it now.
	 * 
	 * @return Matrix* A Matrix array of size 2, containing L and U matrices
	 */
	Matrix* decomposeLU() const;

	/**
	 * @brief Decompose a matrix into two components Q and R where \n
	 * Q: Orthonormal matrix \n
	 * R: Upper triangular matrix
	 * 
	 * @return Matrix* A Matrix array of size 2, containing Q and R matrices
	 */
	Matrix* decomposeQR() const;

	/**
	 * @brief Compute eigen values \f$ \lambda \f$ of Matrix \f$ A \f$ where \f$ A - \lambda I = O \f$
	 * 
	 * @return float* An array containing the eigen values
	 */
	float* eigenvalues() const;

	/**
	 * @brief Same as `covariance()`
	 * 
	 * @param sample `true` if sample, `false` if population. Default `true`
	 * @return Matrix The covariance Matrix
	 */
	Matrix cov(bool sample = true) const;

	/**
	 * @brief For the Matrix \f$ M_{n \times d} \f$ where \n
	 * \f$ n \f$: number of samples \n
	 * \f$ d \f$: number of features \n
	 * compute the feature covariance Matrix
	 * \f$ Cov(M)_{n \times n} = \frac{M^T \times M}{n - \left\{ \begin{array}{cl} 1 & sample \\ 0 & population \end{array} \right. } \f$
	 * 
	 * @param sample `true` if sample, `false` if population. Default `true`
	 * @return Matrix The covariance Matrix
	 */
	Matrix covariance(bool sample = true) const;
};

/**
 * @brief The `Vector` class. Each Vector instance is a Matrix as well. \n
 * Mathematically, a Vector instance is a column Vector
 * 
 */
class Vector: public Matrix {

public:

	/**
	 * @brief Construct a new empty Vector object
	 */
	Vector();

	/**
	 * @brief Construct a new Vector object
	 * 
	 * @param size Number of elements in the vector
	 * @param rule (optional) Initialization rule. Default `Initialize::ZEROS` \n Check note at Matrix::Matrix(dim_t, dim_t, Initialize, float, float)
	 * @param a (optional) \f$ a \f$ for uniform distribution, \f$ \mu \f$ for normal distribution. Default \f$ 0 \f$
	 * @param b (optional) \f$ b \f$ for uniform distribution, \f$ \sigma \f$ for normal distribution. Default \f$ 1 \f$
	 */
	Vector(const dim_t size, Initialize rule = Initialize::ZEROS, float a = 0.0f, float b = 1.0f);

	/**
	 * @brief Construct a new Vector object from a Matrix \n 
	 * The Matrix gets flattened row-wise into a column Vector \n
	 * To flatten colums-wise, try transposing the Matrix
	 * 
	 * @param m Matrix
	 */
	Vector(const Matrix &m);

	/**
	 * @brief Create a new Vector object using a float array. \n
	 * Used for direct initialization. \n
	 * Example:
	 * ```cpp
	 * Vector V({1, 2, 3, 4});
	 * ```
	 * The above code would initialize the Vector as
	 * \f$ V = \begin{bmatrix} 1 \\ 2 \\ 3 \\ 4 \end{bmatrix} \f$
	 *
	 * @param array An array to initialize the Vector
	 */
	Vector(std::initializer_list<float> array);

	/**
	 * @brief Construct a new Vector object from `std::vector<float>` object
	 * 
	 * @param vec std::vector<float>
	 */
	Vector(const std::vector<float>& vec);

	/**
	 * @brief Convert Vector to std::vector
	 * 
	 * @return std::vector<float> 
	 */
	std::vector<float> toStdVector();

	/**
	 * @brief Number of elements in the Vector
	 * 
	 * @return dim_t 
	 */
	dim_t len() const;

	/**
	 * @brief Get element \f$ V_i \f$
	 * 
	 * @param i Index
	 * @return float 
	 */
	float get(const dim_t i) const;

	/**
	 * @brief Insert/Assign element \f$ V_i \f$
	 * 
	 * @param i Index
	 * @param value Value to be assigned
	 */
	void set(const dim_t i, const float value);

	/**
	 * @brief Display the Vector
	 * ```
	 * 	V.print();
	 * ```
	 * If \f$ V = \begin{bmatrix} 1 \\ 2 \\ 3 \\ 4 \end{bmatrix} \f$ then output
	 * ```
	 * 	[	1	2	3	4	]
	 * ```
	 * > [!note]
	 * > A Vector is a column Vector even though it is displayed horizontally.
	 * 
	 */
	void print() const;

	/**
	 * @brief Sum of elements in the Vector
	 * 
	 * @return float 
	 */
	float sum() const;

	/**
	 * @brief Dot product of two Vector objects \f$ V_1 \cdot V_2 \f$
	 * 
	 * @param v The second Vector
	 * @return float Dot product
	 */
	float operator*(const Vector &v) const;

	// Transpose
	Matrix operator~() const;

	/**
	 * @brief Same as transpose()
	 * 
	 * @return Matrix 
	 */
	Matrix T() const;

	/**
	 * @brief Transpose of a Vector. Changes column Vector to row Vector. \n 
	 * A row Vector is considered a Matrix. This is done to avoid anomalies in Matrix multiplication. \n 
	 * Also works with `V.T()` and `~V` where `V` is a Vector
	 * 
	 * @return Matrix the row Vector in the form of a Matrix
	 */
	Matrix transpose() const;

	/**
	 * @brief Compute Euclidean norm \f$ ||\mathrm{V}|| \f$
	 * 
	 * @return float 
	 */
	float norm() const;

	/**
	 * @brief Normalise the Vector \n 
	 * \f$ \hat{\mathrm{V}} = \frac{\mathrm{V}}{||\mathrm{V}||} \f$
	 * 
	 * @return Vector 
	 */
	Vector normalised() const;

	/**
	 * @brief Normalise the Vector in-place
	 * 
	 */
	void normalise();
};

// Vector solveLinearEq(Matrix A, Vector b);

#endif