#pragma once
#include "../../NTPreprocessor.h"

namespace NT_GRAPHICS{
	struct Size {
		Size() = default;
		Size(float _width, float _height) :
			width(_width), height(_height) {
		}

		void Width(float value) {
			width = value;
		}
		void Height(float value) {
			height = value;
		}

		float Width() const {
			return width;
		}
		float Height() const {
			return height;
		}

		bool operator==(const Size& o) const {
			return (
				this->height == o.height &&
				this->width == o.width
				);
		}

		bool operator!=(const Size& o) const {
			return !(*this == o);
		}

	private:
		float width = 0;
		float height = 0;
	};
}