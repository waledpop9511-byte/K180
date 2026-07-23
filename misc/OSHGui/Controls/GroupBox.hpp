/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_GROUPBOX_HPP
#define OSHGUI_GROUPBOX_HPP

#include "Panel.hpp"

namespace OSHGui
{
	class Label;

	/**
	 * Stellt ein Steuerelement dar, dass einen Rahmen um eine Gruppe
	 * von Steuerlementen anzeigt, der eine Beschriftung enthalten kann.
	 */
	class OSHGUI_EXPORT GroupBox : public Panel
	{
	public:
		using Panel::SetSize;

		/**
		 * Class constructor.
		 */
		GroupBox();

		/**
		 * Sets the height and width of the control.
		 *
		 * \param size
		 */
		virtual void SetSize(const Drawing::SizeI &size) override;
		/**
		 * Legt den Text fest.
		 *
		 * \param text
		 */
		void SetText(const Misc::UnicodeString &text);
		/**
		 * Gibt den Text zurück.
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
		 * Gibt eine Liste der untergeordneten Steuerelemente zurück.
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

		virtual void DrawSelf(Drawing::RenderContext &context) override;

	protected:
		virtual void PopulateGeometry() override;
		
	private:
		Label *captionLabel_;
		Panel *containerPanel_;
	};
}

#endif