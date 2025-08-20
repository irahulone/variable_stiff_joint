
#include <algorithm>
#include "math.h"

#ifndef Vector2_HPP
#define Vector2_HPP



template <typename T>
class Vector2
{
public:
    Vector2() = default;
    Vector2(T x, T y);
    Vector2(const Vector2& other);
    Vector2& operator=(const Vector2& other);
    ~Vector2() = default;



    double getMagnitude() const;
    Vector2 getUnit() const;

    double cross(const Vector2& other) const;
    double dot(const Vector2& other) const;

    double angle(const Vector2& other) const;
    double signedAngle(const Vector2& other) const;

 
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(T scalar) const;
    Vector2 operator/(T scalar) const;
    
    bool operator==(const Vector2& other) const;
    bool operator!=(const Vector2& other) const;

    const T& x = x_;
    const T& y = y_;

    void setX(T x);
    void setY(T y);

private:
    T x_ = 0;
    T y_ = 0;

    void invalidateCache() const;

    mutable double cachedMagnitude = 0.0;
    mutable bool magnitudeInvalid = true;

    mutable T cachedUnitX = 0;
    mutable T cachedUnitY = 0;
    mutable bool unitInvalid = true;
};



template <typename T>
Vector2<T>::Vector2(T x, T y) : x_(x), y_(y) {
    unitInvalid = true;
    magnitudeInvalid = true;
}

template <typename T>
Vector2<T>::Vector2(const Vector2& other) : x_(other.x), y_(other.y),
    cachedMagnitude(other.cachedMagnitude),
    magnitudeInvalid(other.magnitudeInvalid),
    unitInvalid(other.unitInvalid),
    cachedUnitX(other.cachedUnitX),
    cachedUnitY(other.cachedUnitY)
{}

template <typename T>
Vector2<T>& Vector2<T>::operator=(const Vector2& other) {
    if (this != &other) {
        x_ = other.x;
        y_ = other.y;
        cachedMagnitude = other.cachedMagnitude;
        magnitudeInvalid = other.magnitudeInvalid;
        unitInvalid = other.unitInvalid;
        cachedUnitX = other.cachedUnitX;
        cachedUnitY = other.cachedUnitY;
    }
    return *this;
}


template <typename T>
double Vector2<T>::getMagnitude() const {
    if (magnitudeInvalid) {
        cachedMagnitude = std::hypot(x, y);
        magnitudeInvalid = false;
    }
    return cachedMagnitude;
}

template <typename T>
Vector2<T> Vector2<T>::getUnit() const {
    if (unitInvalid) {
        double mag = getMagnitude();
        if (mag == 0) {
            cachedUnitX = 0;
            cachedUnitY = 0;
        } else {
            cachedUnitX = static_cast<T>(x / mag);
            cachedUnitY = static_cast<T>(y / mag);
        }
        unitInvalid = false;
    }
    return Vector2<T>(cachedUnitX, cachedUnitY);
}

template <typename T>
double Vector2<T>::dot(const Vector2& other) const {
    return static_cast<double>(x) * other.x + static_cast<double>(y) * other.y;
}

template <typename T>
double Vector2<T>::cross(const Vector2& other) const {
    return static_cast<double>(x) * other.y - static_cast<double>(y) * other.x;
}

template <typename T>
double Vector2<T>::angle(const Vector2<T>& other) const {
    double dot = Dot(other);
    double magA = getMagnitude();
    double magB = other.getMagnitude();

    if (magA == 0 || magB == 0) {
        return 0.0;
    }

    double cosine = dot / (magA * magB);

    
    cosine = std::clamp(cosine,-1.0,1.0);

    return std::acos(cosine);
}

template <typename T>
double Vector2<T>::signedAngle(const Vector2<T>& other) const {
    return std::atan2(this->cross(other),this->dot(other));
}



template <typename T>
void Vector2<T>::invalidateCache() const {
    unitInvalid = true;
    magnitudeInvalid = true;
}


template <typename T>
Vector2<T> Vector2<T>::operator+(const Vector2& other) const {
    return Vector2<T>(x + other.x, y + other.y);
}

template <typename T>
Vector2<T> Vector2<T>::operator-(const Vector2& other) const {
    return Vector2<T>(x - other.x, y - other.y);
}

template <typename T>
Vector2<T> Vector2<T>::operator*(T scalar) const {
    return Vector2<T>(x * scalar, y * scalar);
}

template <typename T>
Vector2<T> Vector2<T>::operator/(T scalar) const {
    return Vector2<T>(x / scalar, y / scalar);
}

template <typename T>
bool Vector2<T>::operator==(const Vector2& other) const {
    return x == other.x && y == other.y;
}

template <typename T>
bool Vector2<T>::operator!=(const Vector2& other) const {
    return !(*this == other);
}

template <typename T>
inline void Vector2<T>::setX(T x)
{
    invalidateCache();
    x_ = x;
}

template <typename T>
inline void Vector2<T>::setY(T y)
{
    invalidateCache();
    y_ = y;
}

#endif