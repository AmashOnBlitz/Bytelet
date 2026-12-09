#pragma once
#include "../../NTPreprocessor.h"

namespace NT_GRAPHICS{
	struct Size {
		Size() = default;
		Size(float _width, float _height) :
			mWidth(_width), mHeight(_height) {
		}

		void Width(float value) {
			mWidth = value;
		}
		void Height(float value) {
			mHeight = value;
		}

		float Width() const {
			return mWidth;
		}
		float Height() const {
			return mHeight;
		}

		bool operator==(const Size& o) const {
			return (
				this->mHeight == o.mHeight &&
				this->mWidth == o.mWidth
				);
		}

		bool operator!=(const Size& o) const {
			return !(*this == o);
		}

	private:
		float mWidth = 0;
		float mHeight = 0;
	};
}