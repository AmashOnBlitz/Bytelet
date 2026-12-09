#pragma once 
#include "../../NTPreprocessor.h"

namespace NT_GRAPHICS {
	//IMP: Hex operates only on 0xRRGGBB, no alpha
	//but alpha can be get and set using Color.Alpha() 
	struct Color {
		Color() = default;

		Color(
			float red,
			float green,
			float blue,
			float alpha = 255.0f
		) {
			Red(red);
			Green(green);
			Blue(blue);
			Alpha(alpha);
		}

		void FromHex(uint32_t hex) {
			if (hex > 0xFFFFFF)
				throw NativeError{ "Hex color must be 0xRRGGBB" };

			Red(static_cast<float>((hex >> 16) & 0xFF));
			Green(static_cast<float>((hex >> 8) & 0xFF));
			Blue(static_cast<float>(hex & 0xFF));
		}

		uint32_t ToHex() const {
			return (
				(static_cast<uint32_t>(std::round(r)) << 16) |
				(static_cast<uint32_t>(std::round(g)) << 8) |
				static_cast<uint32_t>(std::round(b)));
		}

		Color(uint32_t hex, float alpha = 255.0f) {
			FromHex(hex);
			Alpha(alpha);
		}

		bool operator==(const Color& other) const {
			return (
				r == other.r &&
				g == other.g &&
				b == other.b &&
				a == other.a
				);
		}

		bool operator!=(const Color& o) const {
			return !(*this == o);
		}

		void Red(float value) {
			VerifyChannel(value, "Red");
			r = value;
		}
		// both works: 
		// color.Red(20), color.Red(0xFF)

		void Green(float value) {
			VerifyChannel(value, "Green");
			g = value;
		}

		void Blue(float value) {
			VerifyChannel(value, "Blue");
			b = value;
		}

		void Alpha(float value) {
			VerifyChannel(value, "Alpha");
			a = value;
		}

		float Red() const {
			return r;
		}

		float Green() const {
			return g;
		}

		float Blue() const {
			return b;
		}

		float Alpha() const {
			return a;
		}

	private:
		float r = 255.0f;
		float g = 255.0f;
		float b = 255.0f;
		float a = 255.0f;

		static void VerifyChannel(float value, const char* name) {
			if (!(value >= 0.0f && value <= 255.0f))
				throw NativeError{
					std::string(name) +
					" must be 0..255, got " +
					std::to_string(value)
			};
		}
	};
}