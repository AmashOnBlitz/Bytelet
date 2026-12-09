#pragma once
#include "../../NTPreprocessor.h"
#include "Size.h"
#include "Point.h"
#include "Line.h"

namespace NT_GRAPHICS {
	
	struct Rect {
		Rect() = default;
		Rect(
			float x,
			float y,
			float width,
			float height)
		{
			mPos.X(x);
			mPos.Y(y);
			mSize.Width(width);
			mSize.Height(height);
		}

		Rect(
			Point position,
			float width,
			float height
		) {
			mPos = position;
			mSize.Width(width);
			mSize.Height(height);
		}

		Rect(
			float x,
			float y,
			Size _size
		) {
			mPos.X(x);
			mPos.Y(y);
			mSize = _size;
		}

		Rect(
			Point position,
			Size size
		) : mPos(position), mSize(size) {

		}

		void X(float xPos) {
			this->mPos.X(xPos);
		}
		void Y(float yPos) {
			this->mPos.Y(yPos);
		}
		void Pos(Point position) {
			this->mPos = position;
		}
		void Height(float val) {
			this->mSize.Height(val);
		}
		void Width(float val) {
			this->mSize.Width(val);
		}
		void Size(NT_GRAPHICS::Size size) {
			this->mSize = size;
		}
		void Left(float value) {
			float right = this->Right();
			this->X(value);
			this->Width(right - value);
		}
		void Right(float value) {
			this->Width(value - this->Left());
		}
		void Top(float value) {
			float bottom = this->Bottom();
			this->Y(value);
			this->Height(bottom - value);
		}
		void Bottom(float value) {
			this->Height(value - this->Top());
		}

		float X() const {
			return this->mPos.X();
		}
		float Y() const {
			return this->mPos.Y();
		}
		Point Pos() const {
			return this->mPos;
		}
		float Width() const {
			return this->mSize.Width();
		}
		float Height() const {
			return this->mSize.Height();
		}
		NT_GRAPHICS::Size Size() const {
			return this->mSize;
		}
		float Left() const {
			return this->mPos.X();
		}
		float Right() const {
			return this->mPos.X() + this->mSize.Width();
		}
		float Top() const {
			return this->mPos.Y();
		}
		float Bottom() const {
			return this->mPos.Y() + this->mSize.Height();
		}
		bool IsEmpty() const {
			return Width() == 0 || Height() == 0;
		}

		bool InBound(const Point& point) const {
			return (
				Left() <= point.X() &&
				Right() >= point.X() &&
				Top() <= point.Y() &&
				Bottom() >= point.Y()
				);
		}

		bool Intersects(const Point& point) const {
			return InBound(point);
		}

		bool InBound(const Rect& rect) const {
			return InBoundOrIntersects(rect, false);
		}

		bool Intersects(const Rect& rect) const {
			return InBoundOrIntersects(rect, true);
		}

		bool operator==(const Rect& oth) const{
			return (
				this->Top() == oth.Top() &&
				this->Bottom() == oth.Bottom() &&
				this->Right() == oth.Right() &&
				this->Left() == oth.Left()
				);
		}

		bool operator!=(const Rect& oth) const {
			return !(*this == oth);
		}

	private:
		bool InBoundOrIntersects(const Rect& rect, bool checkIntersection) 
		const {
			Point p1 = { rect.Left(), rect.Top() };
			Point p2 = { rect.Right(), rect.Top() };
			Point p3 = { rect.Left(), rect.Bottom() };
			Point p4 = { rect.Right(), rect.Bottom() };
			if (checkIntersection) {
				if (
					this->InBound(p1) ||
					this->InBound(p2) ||
					this->InBound(p3) ||
					this->InBound(p4) ||
					rect.InBound({ Left(), Top() }) ||
					rect.InBound({ Right(), Top() }) ||
					rect.InBound({ Left(), Bottom() }) ||
					rect.InBound({ Right(), Bottom() })
					) {
					return true;
				}

				std::array<Line, 4> edges1 = Edges();
				std::array<Line, 4> edges2 = rect.Edges();
				for (const Line& edge1 : edges1) {
					for (const Line& edge2 : edges2) {
						if (edge1.Intersects(edge2))
							return true;
					}
				}

				return false;
			}
			else {
				return (
					InBound(p1) &&
					InBound(p2) &&
					InBound(p3) &&
					InBound(p4)
					);
			}
		}

		std::array<Line, 4> Edges() const {
			return {
				Line(Left(), Top(), Right(), Top()),
				Line(Right(), Top(), Right(), Bottom()),
				Line(Right(), Bottom(), Left(), Bottom()),
				Line(Left(), Bottom(), Left(), Top())
			};
		}

	private:
		Point mPos = { 0,0 };
		NT_GRAPHICS::Size mSize;
	};
}