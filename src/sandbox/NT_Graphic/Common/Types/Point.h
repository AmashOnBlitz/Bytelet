#pragma once
#include "../../NTPreprocessor.h"

namespace NT_GRAPHICS{
	struct Point {
		Point() = default;
		Point(float _x, float _y) : mX(_x), mY(_y) {}

		void X(float _x) {
			mX = _x;
		}
		void Y(float _y) {
			mY = _y;
		}

		float X() const {
			return mX;
		}
		float Y() const {
			return mY;
		}

		float DistanceFrom(const Point& point) const {
			return (
				std::sqrt(
				std::pow((this->X() - point.X()), 2) +
				std::pow((this->Y() - point.Y()), 2)
				)
			);
		}

		bool IsValid() const {
			return (
				std::isfinite(this->X()) &&
				std::isfinite(this->Y())
				);
		}

		bool operator==(const Point& o) const {
			return (
				this->mX == o.mX &&
				this->mY == o.mY
				);
		}

		bool operator!=(const Point& o) const {
			return !(*this == o);
		}

	private:
		float mX = 0;
		float mY = 0;
	};
}