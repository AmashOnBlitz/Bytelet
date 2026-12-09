#pragma once
#include "../../NTPreprocessor.h"
#include "Size.h"
#include "Point.h"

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
		Point mPos = { 0,0 };
		NT_GRAPHICS::Size mSize;
	};
}