/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_TABPAGE_HPP
#define OSHGUI_TABPAGE_HPP

#include "Panel.hpp"
#include "TabControl.hpp"

namespace OSHGui
{
	/**
	 * Wird zum Gruppieren von Auflistungen von Steuerelementen verwendet.
	 */
	class OSHGUI_EXPORT TabPage : public Panel
	{
		friend TabControl;

	public:
		using Panel::SetSize;

		/**
		 * Class constructor.
		 */
		TabPage();
		
		/**
		 * Sets the height and width of the control.
		 *
		 * \param size
		 */
		virtual void SetSize(const Drawing::SizeI &size) override;
		/**
		 * Sets the parent control.
		 * Can only be a TabControl!
		 *
		 * \param parent
		 */
		virtual void SetParent(Control *parent) override;

		/**
		 * Fill background with image.
		 *
		 * \param image
		 */
		void SetBackGround(const Drawing::ImagePtr &image);

		/**
		 * Specifies the text.
		 *
		 * \param text
		 */
		void SetText(const Misc::UnicodeString &text);
		/**
		 * Gets the text.
		 *
		 * \return the Text
		 */
		const Misc::UnicodeString& GetText() const;
		/**
		 * Change Default Button Image
		 *
		 * \param image,imagefocus
		 */
		void SetButtonImage(const Drawing::ImagePtr &image, const Drawing::ImagePtr &imageFocus);

		const Drawing::ImagePtr GetButtonImage() const { return Buttonimage_; }
		const Drawing::ImagePtr GetButtonImageFocused() const { return ButtonimageFocused_; }

		/**
		 * Returns a list of child controls.
		 *
		 * \return parent
		 */
		virtual const std::deque<Control*>& GetControls() const override;

		/**
		 * Adds a child control.
		 *
		 * \param control
		 */
		virtual void AddControl(Control *control) override;
		/**
		 * Removes a child control.
		 *
		 * \param control
		 */
		virtual void RemoveControl(Control *control) override;

	protected:
		virtual void DrawSelf(Drawing::RenderContext &context) override;
		virtual void PopulateGeometry();

	private:
		Drawing::ImagePtr image_;
		Drawing::ImagePtr Buttonimage_;
		Drawing::ImagePtr ButtonimageFocused_;
		Misc::UnicodeString text_;

		Panel *containerPanel_;
		TabControl::TabControlButton *button_;
	};
}

#endif