/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_BUTTON_HPP
#define OSHGUI_BUTTON_HPP

#include "Control.hpp"
#include "Label.hpp"

namespace OSHGui
{
	/**
	 * Stellt ein Schaltflächen-Steuerelement dar.
	 */
	class OSHGUI_EXPORT Button : public Control
	{
	public:
		using Control::SetSize;

		/**
		 * Class constructor.
		 */
		Button();

		/**
		 * Determines whether the control's size automatically adjusts to its content.
		 *
		 * \param autoSize
		 */
		virtual void SetAutoSize(bool autoSize) override;
		/**
		 * Sets the height and width of the control.
		 *
		 * \param size
		 */
		virtual void SetSize(const Drawing::SizeI &size) override;
		/**
		 * Specifies the text. If autoSize = true, the size is automatically adjusted.
		 *
		 * \param text
		 */
		void SetText(const Misc::UnicodeString &text);
		void SetButtonImage(Drawing::ImagePtr &image, Drawing::ImagePtr &imageFocus, Drawing::ImagePtr &imagePress, Drawing::ImagePtr &imageDisable);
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
		 * Berechnet die absolute Position des Steuerelements.
		 */
		virtual void CalculateAbsoluteLocation() override;

		virtual void DrawSelf(Drawing::RenderContext &context) override;

		virtual void SetEnabled(bool enabled) override;
	protected:
		virtual void SetImage(Drawing::ImagePtr &image);

		virtual void CalculateLabelLocation();
		
		virtual void PopulateGeometry();

		virtual bool OnKeyUp(const KeyboardMessage &keyboard) override;
		virtual void OnMouseDown(const MouseMessage &mouse) override;
		virtual void OnMouseMove(const MouseMessage &mouse) override;
		virtual void OnMouseUp(const MouseMessage &mouse) override;
		virtual void OnMouseLeave(const MouseMessage &mouse) override;
		std::unique_ptr<Label> label_;

	private:
		Drawing::ImagePtr image_;
		Drawing::ImagePtr imageNormal_;
		Drawing::ImagePtr imageFocused_;
		Drawing::ImagePtr imagePressed_;
		Drawing::ImagePtr imageDisaled_;
		static const Drawing::SizeI DefaultSize;
		static const Drawing::PointI DefaultLabelOffset;
	};
}

#endif