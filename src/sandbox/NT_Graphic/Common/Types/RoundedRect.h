#pragma once
#include "../../NTPreprocessor.h"
#include "Rect.h"
#include "Size.h"

namespace NT_GRAPHICS {
    class RoundedRect : public Rect {
    public:
        using Rect::Rect;

        RoundedRect(
            float x,
            float y,
            float width,
            float height,
            float radiusX,
            float radiusY
        ) : Rect(x, y, width, height),
            mRadiusX(radiusX),
            mRadiusY(radiusY) {

        }

        RoundedRect(
            Point position,
            float width,
            float height,
            float radiusX,
            float radiusY
        ) :Rect(position, width, height),
            mRadiusX(radiusX),
            mRadiusY(radiusY) {

        }

        RoundedRect(
            float x,
            float y,
            NT_GRAPHICS::Size size,
            float radiusX,
            float radiusY
        ) :Rect(x, y, size),
            mRadiusX(radiusX),
            mRadiusY(radiusY) {

        }

        RoundedRect(
            Point position,
            NT_GRAPHICS::Size size,
            float radiusX,
            float radiusY
        ) :Rect(position, size),
            mRadiusX(radiusX), mRadiusY(radiusY) {
        }

        void RadiusX(float value) {
            mRadiusX = value;
        }
        void RadiusY(float value) {
            mRadiusY = value;
        }

        float RadiusX() const {
            return mRadiusX;
        }
        float RadiusY() const {
            return mRadiusY;
        }

    private:
        float mRadiusX = 0;
        float mRadiusY = 0;
    };
}

//funcs to be handled after creating ellipse and circle
//Method
//InBound(Point)
//Intersects(Point)
//InBound(Rect)
//Intersects(Rect)
//InBound(RoundedRect)
//Intersects(RoundedRect)
//operator==
//operator!=