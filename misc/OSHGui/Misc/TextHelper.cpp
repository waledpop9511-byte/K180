/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#include "TextHelper.hpp"
#include "Exceptions.hpp"

namespace OSHGui
{
	namespace Misc
	{
		TextHelper::TextHelper(const Drawing::FontPtr &font)
		{
			SetFont(font);
		}
		//---------------------------------------------------------------------------
		void TextHelper::SetFont(const Drawing::FontPtr &font)
		{
			if (font == nullptr)
			{
				#ifndef OSHGUI_DONTUSEEXCEPTIONS
				throw ArgumentNullException("font");
				#endif
				return;
			}
		
			font_ = font;
			RefreshSize();
		}
		//---------------------------------------------------------------------------

		void TextHelper::SetText(const UnicodeString& text)
		{
			textUnicode_ = text;
			RefreshSize();
		}



		//---------------------------------------------------------------------------
		void TextHelper::Append(const UnicodeChar character)
		{
			textUnicode_.append(1, character);
			RefreshSize();
		}
		//---------------------------------------------------------------------------
		void TextHelper::Append(const UnicodeString &text)
		{
			textUnicode_.append(text);
			RefreshSize();
		}
		//---------------------------------------------------------------------------
		void TextHelper::Insert(int position, const UnicodeChar character)
		{
			textUnicode_.insert(position, 1, character);
			RefreshSize();
		}
		//---------------------------------------------------------------------------
		void TextHelper::Insert(int position, const UnicodeString &text)
		{
			textUnicode_.insert(position, text);
			RefreshSize();
		}
		//---------------------------------------------------------------------------
		void TextHelper::Clear()
		{
			textUnicode_.clear();
			RefreshSize();
		}
		//---------------------------------------------------------------------------
		void TextHelper::Remove(int index, int length)
		{
			if (index >= textUnicode_.length())
			{
				return;
			}
			if (index + length > static_cast<int>(textUnicode_.length()))
			{
				length = textUnicode_.length() - index;
			}
			textUnicode_.erase(index, length);
			RefreshSize();
		}
		//---------------------------------------------------------------------------
		int TextHelper::GetLength() const
		{
			return textUnicode_.length();
		}
		//---------------------------------------------------------------------------
		
		const UnicodeString& TextHelper::GetText() const
		{
			return textUnicode_;
		}

		//---------------------------------------------------------------------------
		const Drawing::SizeF& TextHelper::GetSize() const
		{
			return size_;
		}
		//---------------------------------------------------------------------------
		void TextHelper::RefreshSize()
		{
			size_ = GetStringSize(0);
		}
		//---------------------------------------------------------------------------
		Drawing::PointF TextHelper::GetCharacterPosition(int index, bool trailing) const
		{
			if (GetLength() == 0)
			{
				return Drawing::PointF(0, 0);
			}
			if (index == 0)
			{
				if (!trailing)
				{
					return Drawing::PointF(0, 0);
				}
			}
			
			const auto substring = textUnicode_.substr(0, trailing ? index + 1 : index);
			const Drawing::SizeF size(font_->GetTextExtent(substring), font_->GetFontHeight());
			
			return Drawing::PointF(size.Width, size.Height);//Drawing::PointF(size.Width - 2, size.Height < font->GetSize() ? font->GetSize() : size.Height);
		}
		//---------------------------------------------------------------------------
		Drawing::SizeF TextHelper::GetStringSize(int index, int size) const
		{
			if (GetLength() == 0 || size == 0)
			{
				return Drawing::SizeF(0, font_->GetFontHeight());
			}
			if (index >= GetLength())
			{
				index = GetLength() - 1;
			}

			const auto substring = size == -1 ? textUnicode_.substr(index) : textUnicode_.substr(index, size);
			return Drawing::SizeF(font_->GetTextExtent(substring), font_->GetFontHeight());
		}
		//---------------------------------------------------------------------------
		int TextHelper::GetClosestCharacterIndex(const Drawing::PointF &position) const
		{
			auto distance = 0xFFFF;
			auto result = 0;

			if (position.Left >= size_.Width)
			{
				return textUnicode_.length() + 1;
			}

			for (unsigned int i = 0; i < textUnicode_.length(); ++i)
			{
				const auto charPosition = GetCharacterPosition(i);

				const auto actualDistance = std::abs(charPosition.Left - position.Left);
				if (actualDistance > distance)
				{
					break;
				}

				distance = actualDistance;
				result = i;
			}

			return result;
		}
		//---------------------------------------------------------------------------
	}
}