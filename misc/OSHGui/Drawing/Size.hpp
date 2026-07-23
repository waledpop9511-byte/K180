/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_DRAWING_SIZE_HPP
#define OSHGUI_DRAWING_SIZE_HPP

#include "../Exports.hpp"
#include "Point.hpp"

namespace OSHGui
{
	namespace Drawing
	{
		/**
		 * Speichert ein geordnetes Paar von ganzen Zahlen, i. d. R. die Breite
		 * und Höhe eines Rechtecks.
		 */
		template<typename Val>
		class OSHGUI_EXPORT Size
		{
		public:
			/**
			 * Creates a sizeF object without dimensions.
			 */
			Size()
				: Width(Val()),
				  Height(Val())
			{

			}
			/**
			 * Creates a SizeF object with the specified width and height
			 *
			 * \param width
			 * \param height
			 */
			Size(Val width, Val height)
				: Width(std::move(width)),
				  Height(std::move(height))
			{

			}
			
			Size<Val>& operator+=(const Size<Val> &rhs)
			{
				Inflate(rhs.Width, rhs.Height);

				return *this;
			}

			Size<Val>& operator-=(const Size<Val> &rhs)
			{
				Inflate(-rhs.Width, -rhs.Height);

				return *this;
			}

			template<typename Val2>
			Size<Val>& operator*=(const std::pair<Val2, Val2> &rhs)
			{
				Width *= rhs.first;
				Height *= rhs.second;

				return *this;
			}

			template<typename Val2>
			operator Size<Val2>() const
			{
				return Size<Val2>(Width, Height);
			}
			
			/**
			 * Extends the SizeF object by the specified width and height.
			 *
			 * \param width
			 * \param height
			 */
			void Inflate(Val width, Val height)
			{
				//REMOVE ME

				Width += width;
				Height += height;
			}
			/**
			 * Extends the SizeF object.
			 *
			 * \param width
			 * \param height
			 */
			void Inflate(const Size<Val> &size)
			{
				Width += size.Width;
				Height += size.Height;
			}
			/**
			 * Copies the SizeF object and extends it by the specified width and height.
			 *
			 * \param width
			 * \param height
			 * \return size
			 */
			Size<Val> InflateEx(Val width, Val height) const
			{
				//REMOVE ME

				auto temp(*this);
				temp.Inflate(width, height);
				return temp;
			}
			/**
			 * Copies the SizeF object and extends it.
			 *
			 * \param width
			 * \param height
			 * \return size
			 */
			Size<Val> InflateEx(const Size<Val> &size) const
			{
				auto temp(*this);
				temp.Inflate(size);
				return temp;
			}
			
			Val Width;
			Val Height;
		};

		template<typename Val>
		bool operator==(const Size<Val> &lhs, const Size<Val> &rhs)
		{
			return lhs.Width == rhs.Width && lhs.Height == rhs.Height;
		}
		template<typename Val>
		bool operator!=(const Size<Val> &lhs, const Size<Val> &rhs) { return !(lhs == rhs); }
		template<typename Val>
		bool operator<(const Size<Val> &lhs, const Size<Val> &rhs)
		{
			return lhs.Width < rhs.Width && lhs.Height < rhs.Height;
		}
		template<typename Val>
		bool operator>(const Size<Val> &lhs, const Size<Val> &rhs) { return rhs < lhs; }
		template<typename Val>
		bool operator>=(const Size<Val> &lhs, const Size<Val> &rhs) { return !(rhs < lhs); }
		template<typename Val>
		bool operator<=(const Size<Val> &lhs, const Size<Val> &rhs) { return !(rhs > lhs); }

		template<typename Val, typename Val2>
		const Size<Val> operator+(const Size<Val> &lhs, const Size<Val2> &rhs)
		{
			auto temp(lhs);
			temp += rhs;
			return temp;
		}
		template<typename Val, typename Val2>
		const Size<Val> operator-(const Size<Val> &lhs, const Size<Val2> &rhs)
		{
			auto temp(lhs);
			temp -= rhs;
			return temp;
		}
		template<typename Val, typename Val2>
		const Size<Val> operator*(const Size<Val> &lhs, const std::pair<Val2, Val2> &rhs)
		{
			auto temp(lhs);
			temp *= rhs;
			return temp;
		}

		typedef Size<int> SizeI;
		typedef Size<float> SizeF;
	}
}

#endif
