#include <iostream>
#include <vector>
#include <memory>
#include <array>
#include <string>
#include <stdexcept>
#include <cctype>
#include <sstream>
#include <fstream>
#include <list>
#include <deque>
#include <algorithm>
#include <iterator>
#include <forward_list>
#include <cmath>
#include <cassert>

namespace AML {
    template<typename T>
    class vec2 {
    public:
        T x, y;

        vec2(T x, T y) : x(x), y(y) {}
        vec2(T num) : x(num), y(num) {}

        vec2<T> operator+(const vec2<T>& rhs) const {
            return vec2(this->x + rhs.x, this->y + rhs.y);
        }

        T& operator()(int num) {
            assert(num < 3 && num > 0);
            switch (num) {
            case 1: return x;
            case 2: return y;
            default: throw std::out_of_range("Index out of range");
            }
        }

        vec2<T> operator-(const vec2<T>& rhs) const {
            return vec2(this->x - rhs.x, this->y - rhs.y);
        }

        vec2<T> operator*(const vec2<T>& rhs) const {
            return vec2(this->x * rhs.x, this->y * rhs.y);
        }

        vec2<T> scale(int num) const {
            return vec2(num * this->x, num * this->y);
        }

        float length() const {
            return std::sqrt((x * x) + (y * y));
        }

        vec2<T>& normalize() {
            float len = length();
            if (len != 0) {
                x /= len;
                y /= len;
            }
            return *this;
        }
    };

    template<typename T>
    class vec3 {
    public:
        T x, y, z;

        vec3(T x, T y, T z) : x(x), y(y), z(z) {}
        vec3(T num) : x(num), y(num), z(num) {}

        vec3<T> operator+(const vec3<T>& rhs) const {
            return vec3(this->x + rhs.x, this->y + rhs.y, this->z + rhs.z);
        }

        T& operator()(int num) {
            assert(num < 4 && num > 0);
            switch (num) {
            case 1: return x;
            case 2: return y;
            case 3: return z;
            default: throw std::out_of_range("Index out of range");
            }
        }

        vec3<T> operator-(const vec3<T>& rhs) const {
            return vec3(this->x - rhs.x, this->y - rhs.y, this->z - rhs.z);
        }

        vec3<T> operator*(const vec3<T>& rhs) const {
            return vec3(this->x * rhs.x, this->y * rhs.y, this->z * rhs.z);
        }

        vec3<T> scale(int num) const {
            return vec3(num * this->x, num * this->y, num * this->z);
        }

        float length() const {
            return std::sqrt((x * x) + (y * y) + (z * z));
        }

        vec3<T>& normalize() {
            float len = length();
            if (len != 0) {
                x /= len;
                y /= len;
                z /= len;
            }
            return *this;
        }

        vec3<T> cross(const vec3<T>& rhs) const {
            return vec3((this->y * rhs.z - rhs.y * this->z), (rhs.x * this->z - this->x * rhs.z), (this->x * rhs.y - rhs.x * this->y));
        }
    };

    template <typename T>
    class vec4 {
    public:
        T x, y, z, w;

        vec4(T x, T y, T z, T w) : x(x), y(y), z(z), w(w) {}

        T& operator()(int num) {
            assert(num < 5 && num > 0);
            switch (num) {
            case 1: return x;
            case 2: return y;
            case 3: return z;
            case 4: return w;
            default: throw std::out_of_range("Index out of range");
            }
        }

        vec4<T> operator+(const vec4<T>& rhs) const {
            return vec4(this->x + rhs.x, this->y + rhs.y, this->z + rhs.z, this->w + rhs.w);
        }

        vec4<T> operator-(const vec4<T>& rhs) const {
            return vec4(this->x - rhs.x, this->y - rhs.y, this->z - rhs.z, this->w - rhs.w);
        }

        vec4<T> operator*(const vec4<T>& rhs) const {
            return vec4(this->x * rhs.x, this->y * rhs.y, this->z * rhs.z, this->w * rhs.w);
        }

        vec4<T> scale(int num) const {
            return vec4(num * this->x, num * this->y, num * this->z, num * this->w);
        }

        float length() const {
            return std::sqrt((x * x) + (y * y) + (z * z) + (w * w));
        }

        vec4<T>& normalize() {
            float len = length();
            if (len != 0) {
                x /= len;
                y /= len;
                z /= len;
                w /= len;
            }
            return *this;
        }
    };
}

template <typename T, int rows, int columns>
class matrix {
    static_assert(rows >= 1 && rows <= 4 && columns >= 1 && columns <= 4, "Matrix size out of bounds");
public:
    static constexpr int Rows = rows;
    static constexpr int Columns = columns;
    using value_type = T;

    matrix(std::initializer_list<T> lst) {
        if (lst.size() != rows * columns) {
            throw std::invalid_argument("initializer list does not match matrix size");
        }
        std::copy(lst.begin(), lst.end(), m_data.begin());
    }

    matrix(T num = T()) {
        m_data.fill(num);
    }

    T& operator()(int row, int column) {
        if (row < 1 || row > rows || column < 1 || column > columns) {
            throw std::out_of_range("index out of range");
        }
        return m_data[(row - 1) * columns + (column - 1)];
    }

    const T& operator()(int row, int column) const {
        if (row < 1 || row > rows || column < 1 || column > columns) {
            throw std::out_of_range("index out of range");
        }
        return m_data[(row - 1) * columns + (column - 1)];
    }

    matrix operator+(const matrix& mtr2) const {
        if (this->m_data.size() != mtr2.m_data.size()) {
            throw std::invalid_argument("the two matrices must be the same size");
        }

        matrix result = (*this);
        for (size_t i = 0; i < m_data.size(); ++i) {
            result.m_data[i] = m_data[i] + mtr2.m_data[i];
        }
        return result;
    }

    matrix operator-(const matrix& mtr2) const {
        if (this->m_data.size() != mtr2.m_data.size()) {
            throw std::invalid_argument("the two matrices must be the same size");
        }

        matrix result = (*this);
        for (size_t i = 0; i < m_data.size(); ++i) {
            result.m_data[i] = m_data[i] - mtr2.m_data[i];
        }
        return result;
    }

    matrix& Transpose() {
        std::array<T, rows* columns> transposed_arr;
        for (int i = 0; i < columns; ++i) {
            for (int j = 0; j < rows; ++j) {
                transposed_arr[i * rows + j] = m_data[j * columns + i];
            }
        }
        m_data = transposed_arr;
        return *this;
    }

    template<int othercolumns>
    matrix<T, rows, othercolumns> operator*(const matrix<T, columns, othercolumns>& mtr2) const {
        matrix<T, rows, othercolumns> result(T{});
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < othercolumns; ++j) {
                T sum = T();
                for (int k = 0; k < columns; ++k) {
                    sum += (*this)(i + 1, k + 1) * mtr2(k + 1, j + 1);
                }
                result(i + 1, j + 1) = sum;
            }
        }
        return result;
    }

private:
    std::array<T, rows* columns> m_data;
};

template <typename T>
class mat2 : public matrix<T, 2, 2> {
public:
    using matrix<T, 2, 2>::matrix;

    AML::vec2<T> operator*(const AML::vec2<T>& vec) const {
        AML::vec2<T> result(T(0), T(0));

        for (int i = 0; i < 2; ++i) {
            T sum = T();
            for (int j = 0; j < 2; ++j) {
                sum += (*this)(i + 1, j + 1) * vec(j + 1);
            }
            result(i + 1) = sum;
        }

        return result;
    }

    mat2 inverse() const {
        mat2<T> result(T{});
        T determinant = ((*this)(1, 1) * (*this)(2, 2)) - ((*this)(1, 2) * (*this)(2, 1));

        if (determinant == 0) {
            throw std::runtime_error("Matrix is not invertible");
        }

        result(1, 1) = (*this)(2, 2) / determinant;
        result(1, 2) = -(*this)(1, 2) / determinant;
        result(2, 1) = -(*this)(2, 1) / determinant;
        result(2, 2) = (*this)(1, 1) / determinant;

        return result;
    }
};

template <typename T>
class mat3 : public matrix<T, 3, 3> {
public:
    using matrix<T, 3, 3>::matrix;

    AML::vec3<T> operator*(const AML::vec3<T>& vec) const {
        AML::vec3<T> result(0, 0, 0);

        for (int i = 0; i < 3; ++i) {
            T sum = T();
            for (int j = 0; j < 3; ++j) {
                sum += (*this)(i + 1, j + 1) * vec(j + 1);
            }
            result(i + 1) = sum;
        }

        return result;
    }
    mat3 inverse() const {
        mat3<T> result;
        T det =
            (*this)(1, 1) * ((*this)(2, 2) * (*this)(3, 3) - (*this)(2, 3) * (*this)(3, 2)) -
            (*this)(1, 2) * ((*this)(2, 1) * (*this)(3, 3) - (*this)(2, 3) * (*this)(3, 1)) +
            (*this)(1, 3) * ((*this)(2, 1) * (*this)(3, 2) - (*this)(2, 2) * (*this)(3, 1));

        if (det == T(0)) {
            throw std::runtime_error("Matrix is not invertible");
        }

        T invDet = 1 / det;

        result(1, 1) = ((*this)(2, 2) * (*this)(3, 3) - (*this)(2, 3) * (*this)(3, 2)) * invDet;
        result(1, 2) = ((*this)(1, 3) * (*this)(3, 2) - (*this)(1, 2) * (*this)(3, 3)) * invDet;
        result(1, 3) = ((*this)(1, 2) * (*this)(2, 3) - (*this)(1, 3) * (*this)(2, 2)) * invDet;
        result(2, 1) = ((*this)(2, 3) * (*this)(3, 1) - (*this)(2, 1) * (*this)(3, 3)) * invDet;
        result(2, 2) = ((*this)(1, 1) * (*this)(3, 3) - (*this)(1, 3) * (*this)(3, 1)) * invDet;
        result(2, 3) = ((*this)(1, 3) * (*this)(2, 1) - (*this)(1, 1) * (*this)(2, 3)) * invDet;
        result(3, 1) = ((*this)(2, 1) * (*this)(3, 2) - (*this)(2, 2) * (*this)(3, 1)) * invDet;
        result(3, 2) = ((*this)(1, 2) * (*this)(3, 1) - (*this)(1, 1) * (*this)(3, 2)) * invDet;
        result(3, 3) = ((*this)(1, 1) * (*this)(2, 2) - (*this)(1, 2) * (*this)(2, 1)) * invDet;

        for (int i = 1; i <= 3; ++i)
        {
            for (int j = 1; j <= 3; ++j)
            {
                (j % 2 == 0 ? result(i, j) *= -1 : result(i, j) *= 1);
            }
        }
        result.Transpose();
        for (int i = 1; i <= 3; ++i)
        {
            for (int j = 1; i <= 3; ++j)
            {
                result(i, j) *= invDet;
            }
        }
        return result;
    }
};

int main() {
    AML::vec3<float> a(1, 2, 3);
    AML::vec3<float> b(4, 5, 6);

    auto cross = a.cross(b);

    mat3<float> m({
        1,0,0,
        0,1,0,
        0,0,1
        });

    auto result = m * a;

    std::cout << result.x << " " << result.y << " " << result.z << std::endl;
}
