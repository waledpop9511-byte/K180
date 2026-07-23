/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_CHECKBOX_HPP
#define OSHGUI_CHECKBOX_HPP

#include "Control.hpp"

namespace OSHGui
{
	class Label;

	/**
	 * Tritt ein, wenn sich der Wert der Checked-Eigenschaft ändert.
	 */
	typedef Event<void(Control*)> CheckedChangedEvent;
	typedef EventHandler<void(Control*)> CheckedChangedEventHandler;
	
	/**
	 * Stellt ein CheckBox-Steuerelement dar.
	 */
	class OSHGUI_EXPORT CheckBox : public Control
	{
	public:
		/**
		 * Class constructor.
		 */
		CheckBox();

		/**
		 * Legt den checked-Status fest.
		 *
		 * \param checked
		 */
		virtual void SetChecked(bool checked);
		/**
		 * Gibt den checked-Status zurück.
		 *
		 * \return ja / nein
		 */
		virtual bool GetChecked() const;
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
		 * Legt die Fordergrundfarbe des Steuerelements fest.
		 *
		 * \param color
		 */
		virtual void SetForeColor(const Drawing::Color &color) override;
		/**
		 * Ruft das CheckedChangeEvent für das Steuerelement ab.
		 *
		 * \return checkedChangeEvent
		 */
		CheckedChangedEvent& GetCheckedChangedEvent();
		
		/**
		 * Berechnet die absolute Position des Steuerelements.
		 */
		virtual void CalculateAbsoluteLocation() override;

		virtual void DrawSelf(Drawing::RenderContext &context) override;
	
	protected:
		static const Drawing::PointI DefaultLabelOffset;
		static const int DefaultCheckBoxSize = 17;

		virtual void PopulateGeometry() override;

		virtual void OnMouseClick(const MouseMessage &mouse) override;
		virtual bool OnKeyUp(const KeyboardMessage &keyboard) override;

		bool checked_;
		Drawing::PointI checkBoxLocation_;
		Drawing::PointI textLocation_;
		Drawing::PointI checkBoxAbsoluteLocation_;
		
		CheckedChangedEvent checkedChangedEvent_;

		std::unique_ptr<Label> label_;
	};
}

#endif