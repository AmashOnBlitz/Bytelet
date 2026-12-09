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