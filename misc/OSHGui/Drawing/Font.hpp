/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_DRAWING_FONT_HPP
#define OSHGUI_DRAWING_FONT_HPP

#include "FontGlyph.hpp"
#include "Color.hpp"
#include "../Misc/Strings.hpp"
#include "Image.hpp"
#include <map>
#include <vector>
#include <memory>

#undef DrawText

namespace OSHGui
{
	namespace Drawing
	{
		/**
		 * Die Klasse repräsentiert eine Schrift(art).
		 */
		class OSHGUI_EXPORT Font
		{
		public:
			/**
			 * Destruktor.
			 */
			virtual ~Font();

			/**
			 * Prüft, ob der entsprechende Codepoint gezeichnet werden kann.
			 *
			 * \param cp Codepoint
			 * \return true, falls der Codepoint gezeichnet werden kann
			 */
			bool IsCodepointAvailable(uint32_t cp) const
			{
				return (glyphMap.find(cp) != glyphMap.end());
			}

			/**
			 * Draws the text in the GeometryBuffer.
			 *
			 * \param buffer GeometryBuffer
			 * \param text Text
			 * \param position Position des Textes
			 * \param clip Clippingregion
			 * \param colors Farbe(n) der Glyphen
			 * \param spaceExtra zusätzlicher Platz bei einem Leerzeichen
			 * \param scaleX Skalierungsfaktor (default = 1)
			 * \param scaleY Skalierungsfaktor (default = 1)
			 * \return End-X Koordinate des gezeichneten Textes
			 */
			//virtual float DrawText(GeometryBuffer &buffer, const Misc::AnsiString &text, const PointF &position, const RectangleF *clip, const ColorRectangle &colors, const float spaceExtra = 0.0f, const float scaleX = 1.0f, const float scaleY = 1.0f) const;
			virtual float DrawTextUnicode(GeometryBuffer& buffer, const Misc::UnicodeString& text, const PointF& position, const RectangleF* clip, const ColorRectangle& colors, const float spaceExtra = 0.0f, const float scaleX = 1.0f, const float scaleY = 1.0f) const;
			/**
			 * Gets the height of a line of text.
			 *
			 * \param scaleY Skalierungsfaktor (default = 1)
			 * \return Height of a line of text
			 */
			float GetLineSpacing(float scaleY = 1.0f) const
			{
				return height * scaleY;
			}

			/**
			 * Gets the height of the font in pixels.
			 *
			 * \param scaleY scaling factor (default = 1)
			 * \return height of the font
			 */
			float GetFontHeight(float scaleY = 1.0f) const
			{
				return (ascender - descender) * scaleY;
			}

			/**
			 * Gets the height of the largest glyph of the font in pixels.
			 *
			 * \param scaleY Skalierungsfaktor (default = 1)
			 * \return height of the largest glyph of the font
			 */
			float GetBaseline(float scaleY = 1.0f) const
			{
				return ascender * scaleY;
			}

			/**
			 * Gets the width of the drawn text in pixels.
			 * This is the actual width used, while \a GetTextAdvance calculates the theoretical width of the text.
			 *
			 * \param scaleY scaling factor (default = 1)
			 * \return Width of the drawn text
			 * \sa GetTextAdvance
			 */
			virtual float GetTextExtent(const Misc::UnicodeString &text, float scaleX = 1.0f) const;

			/**
			 * Gets the theoretical width of the drawn text in pixels. "Theoretical" means that slanted glyphs can be wider than their actual width.
			 *
			 * \param scaleY Skalierungsfaktor (default = 1)
			 * \return Breite des gezeichneten Textes
			 * \sa GetTextExtent
			 */
			virtual float GetTextAdvance(const Misc::UnicodeString &text, float scaleX = 1.0f) const;

			/**
			 * Ruft den Index des Zeichens ab, das am nächsten zu dem angegebenen Pixel liegt.
			 *
			 * \param text Text
			 * \param pixel Pixel, dessen Index gesucht wird
			 * \param scaleX Skalierungsfaktor (default = 1)
			 * \return Index des gesuchten Zeichens [0, text.length()]
			 */
			size_t GetCharAtPixel(const Misc::UnicodeString &text, float pixel, float scaleX = 1.0f) const
			{
				return GetCharAtPixel(text, 0, pixel, scaleX);
			}

			/**
			 * Ruft den Index des Zeichens ab, das am nächsten zu dem angegebenen Pixel liegt.
			 *
			 * \param text Text
			 * \param start Startindex im Text
			 * \param pixel Pixel, dessen Index gesucht wird
			 * \param scaleX Skalierungsfaktor (default = 1)
			 * \return Index des gesuchten Zeichens [0, text.length()]
			 */
			size_t GetCharAtPixel(const Misc::UnicodeString& text, size_t start, float pixel, float scaleX = 1.0f) const;

			/**
			 * Ruft den zu \a codepoint gehörenden Glyph ab und rastert ihn eventuell.
			 *
			 * \param codepoint Codepoint
			 * \return nullptr, falls der Glyph nicht existiert
			 */
			const FontGlyph* GetGlyphData(uint32_t codepoint) const;

			/**
			* Legt die Display-Größe fest.
			*
			* @param size
			*/
			void DisplaySizeChanged(const SizeF &size);

		protected:
			/**
			 * Class constructor.
			 */
			Font();

			/**
			 * Initialisiert die Glyphen [\a startCodepoint, \a endCodepoint ]
			 *
			 * \param startCodepoint niedrigster Codepoint zum Rastern
			 * \param endCodepoint höchster Codepoint zum Rastern
			 */
			virtual void Rasterise(uint32_t startCodepoint, uint32_t endCodepoint) const;

			/**
			 * Aktuallisiert die Schrift, falls sich ihre Eigenschaften geändert haben.
			 */
			virtual void UpdateFont() = 0;

			/**
			 * Legt den maximalen Codepoint fest.
			 */
			void SetMaxCodepoint(uint32_t codepoint);

			/**
			 * Ruft den zugehörigen Glyphen ab.
			 *
			 * \param codepoint Codepoint
			 * \return nullptr, falls Glyph nicht vorhanden
			 */
			virtual const FontGlyph* FindFontGlyph(const uint32_t codepoint) const;

			float ascender;
			float descender;
			float height;

			float scalingHorizontal;
			float scalingVertical;

			uint32_t maximumCodepoint;

			mutable std::vector<uint32_t> loadedGlyphPages;

			typedef std::map<uint32_t, FontGlyph> CodepointMap;
			typedef CodepointMap::iterator CodepointIterator;
			mutable CodepointMap glyphMap;
		};

		typedef std::shared_ptr<Font> FontPtr;
	}
}

#endif
