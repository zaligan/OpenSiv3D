# pragma once
# include "Common.hpp"
# include "PointVector.hpp"
# include "ColorHSV.hpp"

namespace s3d
{
	/// @brief スーパー楕円
	struct SuperEllipse
	{
		using position_type	= Vec2;
		using size_type		= position_type::value_type;
		using value_type	= position_type::value_type;

		union
		{
			position_type center;
			struct
			{
				value_type x;
				value_type y;
			};
		};

		union
		{
			position_type axes;
			struct
			{
				value_type a;
				value_type b;
			};
		};

		/// @brief 形状パラメータ n
		value_type n = 2.0;

		SIV3D_NODISCARD_CXX20
		SuperEllipse() = default;

		SIV3D_NODISCARD_CXX20
		constexpr SuperEllipse(value_type _x, value_type _y, size_type _a, size_type _b, value_type _n = 2.0) noexcept
			: x(_x), y(_y), a(_a), b(_b), n(_n) {}

		SIV3D_NODISCARD_CXX20
		constexpr SuperEllipse(const position_type& _center, size_type _a, size_type _b, value_type _n = 2.0) noexcept
			: center(_center), a(_a), b(_b), n(_n) {}

		SIV3D_NODISCARD_CXX20
		constexpr SuperEllipse(const position_type& _center, const Vec2& _axes, value_type _n = 2.0) noexcept
			: center(_center), axes(_axes), n(_n) {}

		[[nodiscard]]
		friend constexpr bool operator ==(const SuperEllipse& lhs, const SuperEllipse& rhs) noexcept
		{
			return (lhs.center == rhs.center)
				&& (lhs.axes == rhs.axes)
				&& (lhs.n == rhs.n);
		}

		[[nodiscard]]
		friend constexpr bool operator !=(const SuperEllipse& lhs, const SuperEllipse& rhs) noexcept
		{
			return (lhs.center != rhs.center)
				|| (lhs.axes != rhs.axes)
				|| (lhs.n != rhs.n);
		}

		constexpr SuperEllipse& set(value_type _x, value_type _y, size_type _a, size_type _b, value_type _n) noexcept
		{
			x = _x; y = _y; a = _a; b = _b; n = _n;
			return *this;
		}

		constexpr SuperEllipse& set(const position_type& _center, size_type _a, size_type _b, value_type _n) noexcept
		{
			center = _center; a = _a; b = _b; n = _n;
			return *this;
		}

		constexpr SuperEllipse& set(const position_type& _center, const Vec2& _axes, value_type _n) noexcept
		{
			center = _center; axes = _axes; n = _n;
			return *this;
		}

		[[nodiscard]]
		Polygon asPolygon(uint32 quality = 24) const;

		const SuperEllipse& draw(const ColorF& color = Palette::White) const;
		const SuperEllipse& draw(const ColorF& innerColor, const ColorF& outerColor) const;
	};
}
