# include <Siv3D/Polygon.hpp>
# include <Siv3D/Renderer2D/IRenderer2D.hpp>
# include <Siv3D/Common/Siv3DEngine.hpp>
# include <Siv3D/2DShapes.hpp>
# include <Siv3D/Circular.hpp>
# include <Siv3D/FormatFloat.hpp>
# include <Siv3D/Mouse.hpp>
# include <Siv3D/Cursor.hpp>

namespace s3d
{
	Polygon SuperEllipse::asPolygon(const uint32 quality) const
	{
		if ((a == 0.0) || (b == 0.0) || (n <= 0.0))
		{
			return{};
		}

		const uint32 nVert = Max(quality, 3u);

		Array<Vec2> vertices(nVert, center);
		Vec2* pPos = vertices.data();

		double xMin = center.x;
		double xMax = center.x;
		const double yMin = (center.y - b);
		double yMax = center.y;
		const double d = (Math::TwoPi / nVert);

		const double invN = 2.0 / n;

		for (uint32 i = 0; i < nVert; ++i)
		{
			const double rad = (i * d);
			const double cosT = std::cos(rad);
			const double sinT = std::sin(rad);

			const double px = a * std::copysign(std::pow(std::abs(cosT), invN), cosT);
			const double py = b * std::copysign(std::pow(std::abs(sinT), invN), sinT);

			pPos->moveBy(px, py);

			if (pPos->x < xMin) xMin = pPos->x;
			else if (xMax < pPos->x) xMax = pPos->x;
			if (yMax < pPos->y) yMax = pPos->y;

			++pPos;
		}

		Array<TriangleIndex> indices(nVert - 2);
		TriangleIndex* pIndex = indices.data();

		for (Vertex2D::IndexType i = 0; i < nVert - 2; ++i)
		{
			pIndex->i0 = 0;
			pIndex->i1 = (i + 1);
			pIndex->i2 = (i + 2);
			++pIndex;
		}

		return Polygon{ vertices, indices, RectF{ xMin, yMin, (xMax - xMin), (yMax - yMin) }, SkipValidation::Yes };
	}

	const SuperEllipse& SuperEllipse::draw(const ColorF& color) const
	{
		const Float4 color0 = color.toFloat4();

		SIV3D_ENGINE(Renderer2D)->addSuperEllipse(
			center,
			static_cast<float>(a),
			static_cast<float>(b),
			static_cast<float>(n),
			color0,
			color0
		);

		return *this;
	}

	const SuperEllipse& SuperEllipse::draw(const ColorF& innerColor, const ColorF& outerColor) const
	{
		SIV3D_ENGINE(Renderer2D)->addSuperEllipse(
			center,
			static_cast<float>(a),
			static_cast<float>(b),
			static_cast<float>(n),
			innerColor.toFloat4(),
			outerColor.toFloat4()
		);

		return *this;
	}
}
