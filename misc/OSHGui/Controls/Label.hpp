/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_LABEL_HPP
#define OSHGUI_LABEL_HPP

#include "Control.hpp"
#include "../Misc/TextHelper.hpp"

namespace OSHGui
{
	/**
	 * Stellt ein Label-Steuerelement dar.
	 */
	class OSHGUI_EXPORT Label : public Control
	{
	public:
		/**
		 * Class constructor.
		 */
		Label();
		
		/**
		 * Specifies the text. If autoSize = true, the size is automatically adjusted.
		 *
		 * \param text
		 */
		//void SetText(const Misc::AnsiString &text);
		void SetText(const Misc::UnicodeString& text);
		/**
		 * Gets the text.
		 *
		 * \return the Text
		 */
		const Misc::UnicodeString& GetText() const;
		/**
		 * Sets the font of the text in the control.
		 *
		 * \param font
		 */
		virtual void SetFont(const Drawing::FontPtr &font) override;
		
		/**
		 * Überprüft, ob sich der Punkt innerhalb des Steuerelements befindet.
		 *
		 * \param point
		 * \return ja / nein
		 */
		virtual bool Intersect(const Drawing::PointI &point) const override;
		
	protected:
		virtual void PopulateGeometry() override;

		Misc::TextHelper textHelper_;
	};
}

#endif