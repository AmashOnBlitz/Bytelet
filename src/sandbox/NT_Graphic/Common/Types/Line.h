#pragma once
#include "../../NTPreprocessor.h"
#include "Point.h"

namespace NT_GRAPHICS {
	struct Line {
		Line() = default;
		Line(
			float xStart,
			float yStart,
			float xEnd,
			float yEnd
		) : mStart({ xStart,yStart }), mEnd({ xEnd,yEnd }) {

		}
		Line(
			Point _start,
			float xEnd,
			float yEnd
		) : mStart(_start), mEnd({ xEnd,yEnd }) {

		}
		Line(
			float xStart,
			float yStart,
			Point _end
		) : mStart({ xStart,yStart }), mEnd(_end) {

		}

		void Start(Point _start) {
			mStart = _start;
		}
		void StartX(float val) {
			mStart.X(val);
		}
		void StartY(float val) {
			mStart.Y(val);
		}
		void End(Point _end) {
			mEnd = _end;
		}
		void EndX(float val) {
			mEnd.X(val);
		}
		void EndY(float val) {
			mEnd.Y(val);
		}

		Point Start() const {
			return mStart;
		}
		float StartX() const {
			return mStart.X();
		}
		float StartY() const {
			return mStart.Y();
		}
		Point End() const {
			return mEnd;
		}
		float EndX() const {
			return mEnd.X();
		}
		float EndY() const {
			return mEnd.Y();
		}

		bool Coincides(const Line& line) const {
			return (*this == line);
		}

		bool ParallelTo(const Line& line) const {
			float dx1 = EndX() - StartX();
			float dy1 = EndY() - StartY();
			float dx2 = line.EndX() - line.StartX();
			float dy2 = line.EndY() - line.StartY();
			constexpr float epsilon = 0.000001f;
			return std::abs(dx1 * dy2 - dy1 * dx2) <= epsilon;
		}

		bool Intersects(const Line& line) const {
			const Point& a = mStart;
			const Point& b = mEnd;
			const Point& c = line.mStart;
			const Point& d = line.mEnd;
			float o1 = Cross(a, b, c);
			float o2 = Cross(a, b, d);
			float o3 = Cross(c, d, a);
			float o4 = Cross(c, d, b);
			constexpr float epsilon = 0.000001f;
			bool firstIsPoint = mStart == mEnd;
			bool secondIsPoint = line.mStart == line.mEnd;

			if (firstIsPoint && secondIsPoint)
				return mStart.DistanceFrom(line.mStart) <= epsilon;
			if (firstIsPoint)
				return OnSegment(mStart, line.mStart, line.mEnd);
			if (secondIsPoint)
				return OnSegment(line.mStart, mStart, mEnd);

			if (
				((o1 > epsilon && o2 < -epsilon) ||
				 (o1 < -epsilon && o2 > epsilon)) &&
				((o3 > epsilon && o4 < -epsilon) ||
				 (o3 < -epsilon && o4 > epsilon))
				) {
				return true;
			}

			return (
				(std::abs(o1) <= epsilon &&
				 OnSegment(c, a, b)) ||
				(std::abs(o2) <= epsilon &&
				 OnSegment(d, a, b)) ||
				(std::abs(o3) <= epsilon &&
				 OnSegment(a, c, d)) ||
				(std::abs(o4) <= epsilon &&
				 OnSegment(b, c, d))
				);
		}

		// (NAN, NAN) for non intersecting ones
		// Check with point.IsValid()
		Point IntersectsAt(const Line& line) const {
			if (!Intersects(line))
				return Point(NAN, NAN);
			if (mStart == mEnd)
				return mStart;
			if (line.mStart == line.mEnd)
				return line.mStart;
			float rx = EndX() - StartX();
			float ry = EndY() - StartY();
			float sx = line.EndX() - line.StartX();
			float sy = line.EndY() - line.StartY();
			float denominator = rx * sy - ry * sx;

			constexpr float epsilon = 0.000001f;

			if (std::abs(denominator) <= epsilon) {
				Point result(NAN, NAN);
				bool found = false;

				auto consider = [&](const Point& p) {
					if (!OnSegment(p, mStart, mEnd) ||
						!OnSegment(p, line.mStart, line.mEnd))
						return true;

					if (!found) {
						result = p;
						found = true;
						return true;
					}

					return result.DistanceFrom(p) <= epsilon;
				};

				if (!consider(mStart) ||
					!consider(mEnd) ||
					!consider(line.mStart) ||
					!consider(line.mEnd)) {
					return Point(NAN, NAN);
				}

				return result;
			}

			float qpx = line.StartX() - StartX();
			float qpy = line.StartY() - StartY();
			float t = (qpx * sy - qpy * sx) / denominator;
			return Point(
				StartX() + t * rx,
				StartY() + t * ry
			);
		}

		bool operator==(const Line& o) const {
			return (
				(this->Start() == o.Start() &&
				 this->End() == o.End()) ||
				(this->Start() == o.End() &&
				 this->End() == o.Start())
				);
		}

		bool operator!=(const Line& o) const {
			return !(*this == o);
		}

	private:
			static float Cross(
				const Point& a,
				const Point& b,
				const Point& c
			) {
				return (
					(b.X() - a.X()) * (c.Y() - a.Y()) -
					(b.Y() - a.Y()) * (c.X() - a.X())
					);
			}
			static bool OnSegment(
				const Point& p,
				const Point& a,
				const Point& b
			) {
				constexpr float epsilon = 0.000001f;
				return (
					std::abs(Cross(a, b, p)) <= epsilon &&
					p.X() >= std::min(a.X(), b.X()) - epsilon &&
					p.X() <= std::max(a.X(), b.X()) + epsilon &&
					p.Y() >= std::min(a.Y(), b.Y()) - epsilon &&
					p.Y() <= std::max(a.Y(), b.Y()) + epsilon
					);
			}

	private:
		Point mStart = { 0,0 };
		Point mEnd = { 0,0 };
	};
}