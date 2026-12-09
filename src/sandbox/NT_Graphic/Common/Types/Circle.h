/*
IMP decision: Circle does not inherit from ellipse as it would 
be vague and ambiguous to have funcs such as RadiusX and 
RadiusY in here!
*/
#pragma once
#include "../../NTPreprocessor.h"
#include "Point.h"
namespace NT_GRAPHICS {
	struct Circle {
		Circle() = default;
		Circle(
			float x,
			float y,
			float radius
		) : mPos({ x,y }){
			Radius(radius);
		}
		Circle(
			Point position,
			float radius
		) : mPos(position){
			Radius(radius);
		}

		void Pos(Point position) {
			mPos = position;
		}
		void PosX(float value) {
			mPos.X(value);
		}
		void PosY(float value) {
			mPos.Y(value);
		}
		void Radius(float value) {
			if (value < 0)
				throw NativeError{ "Circle radius cannot be negative" };
			mRadius = value;
		}

		Point Pos() const {
			return mPos;
		}
		float PosX() const {
			return mPos.X();
		}
		float PosY() const {
			return mPos.Y();
		}
		float Radius() const {
			return mRadius;
		}

		float Diameter() const {
			return 2 * mRadius;
		}

		float Circumference() const {
			return 2 * std::numbers::pi * this->mRadius;
		}

		float Area() const {
			return std::numbers::pi * (std::pow(mRadius, 2));
		}

		bool Empty() const {
			return mRadius == 0;
		}

		bool operator==(const Circle& oth) const {
			return (
				this->mRadius == oth.mRadius &&
				this->mPos == oth.mPos
				);
		}

		bool operator!=(const Circle& oth) const {
			return !(*this == oth);
		}

	private:
		Point mPos = { 0.0f,0.0f };
		float mRadius = 0.0f;
	};
}