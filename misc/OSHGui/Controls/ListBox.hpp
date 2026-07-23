/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_LISTBOX_HPP
#define OSHGUI_LISTBOX_HPP

#include "Control.hpp"

namespace OSHGui
{
	class ScrollBar;
	class ListItem;

	/**
	 * Tritt ein, wenn sich der Wert der SelectedIndex-Eigenschaft ändert.
	 */
	typedef Event<void(Control*)> SelectedIndexChangedEvent;
	typedef EventHandler<void(Control*)> SelectedIndexChangedEventHandler;

	/**
	 * Stellt ein Steuerlement zum Anzeigen einer Liste von Elementen dar.
	 */
	class OSHGUI_EXPORT ListBox : public Control
	{
	public:
		using Control::SetSize;

		/**
		 * Class constructor.
		 */
		ListBox();
		virtual ~ListBox();
		
		/**
		 * Sets the height and width of the control.
		 *
		 * \param size
		 */
		virtual void SetSize(const Drawing::SizeI &size) override;
		/**
		 * Sets the font of the text in the control.
		 *
		 * \param font
		 */
		virtual void SetFont(const Drawing::FontPtr &font) override;
		/**
		 * Determines whether the List Box should automatically scroll to item when it is added.
		 *
		 * \param autoScrollEnabled
		 */
		void SetAutoScrollEnabled(bool autoScrollEnabled);
		/**
		 * Gets whether the ListBox should automatically scroll to item when it is added.
		 *
		 * \return autoScrollEnabled
		 */
		bool GetAutoScrollEnabled() const;

		/**
		 * Determines whether the List Box should automatically scroll to item when it is added.
		 *
		 * \param autoScrollEnabled
		 */
		void SetCenterText(bool textCenter);
		/**
		 * Gets whether the ListBox should automatically scroll to item when it is added.
		 *
		 * \return autoScrollEnabled
		 */
		bool GetCenterText() const;
		/**
		 * Returns the item at index.
		 *
		 * \param index
		 * \return the item
		 */
		ListItem* GetItem(int index) const;
		/**
		 * Legt den ausgewählten Index fest.
		 *
		 * \param index
		 */
		void SetSelectedIndex(int index);
		/**
		 * Gibt den ausgewählten Index zurück.
		 *
		 * \return der ausgewählte Index
		 */
		int GetSelectedIndex() const;
		/**
		 * Legt das ausgewählte Item fest.
		 *
		 * \param item
		 */
		void SetSelectedItem(const Misc::UnicodeString&item);
		/**
		 * Retrieves the selected item.
		 *
		 * \return the item
		 */
		ListItem* GetSelectedItem() const;
		/**
		 * Returns the number of items.
		 *
		 * \return Number of items
		 */
		int GetItemsCount() const;
		/**
		 * Gets the SelectedIndex event for the control.
		 *
		 * \return selectedIndexEvent
		 */
		SelectedIndexChangedEvent& GetSelectedIndexChangedEvent();
		/**
		 * Extends the size so that the specified number of items is visible.
		 */
		void ExpandSizeToShowItems(int count);

		/**
		 * Fügt ein neues Item hinzu.
		 *
		 * \param text der Text des Items
		 */
		void AddItem(const Misc::UnicodeString&text);
		void AddItem(ListItem *item);
		void SetScrollBarImage(Drawing::ImagePtr &image, Drawing::ImagePtr &imageFill);
		void SetButtonImage(Drawing::ImagePtr &image, Drawing::ImagePtr &imageFocus, Drawing::ImagePtr &imagePress,bool IsUpButton);
		/**
		 * Fügt ein neues Item am gewählten Index hinzu.
		 *
		 * \param index
		 * \param text der Text des Items
		 */
		void InsertItem(int index, const Misc::UnicodeString&text);
		void InsertItem(int index, ListItem *item);
		/**
		 * Löscht das Item am gewählten Index.
		 *
		 * \param index
		 */
		void RemoveItem(int index);
		/**
		 * Löscht alle Items.
		 */
		void Clear();

		/**
		 * Überprüft, ob sich der Punkt innerhalb des Steuerelements befindet.
		 *
		 * \param point
		 * \return ja / nein
		 */
		virtual bool Intersect(const Drawing::PointI &point) const override;

		virtual void DrawSelf(Drawing::RenderContext &context) override;
	
	protected:
		virtual void PopulateGeometry() override;

		virtual void OnMouseClick(const MouseMessage &mouse) override;
		virtual void OnMouseScroll(const MouseMessage &mouse) override;
		virtual bool OnKeyDown(const KeyboardMessage &keyboard) override;
		virtual bool OnKeyPress(const KeyboardMessage &keyboard) override;

	private:
		static const Drawing::SizeI DefaultSize;
		static const Drawing::SizeI DefaultItemAreaPadding;
		static const int DefaultItemPadding;

		void CheckForScrollBar();
		
		int selectedIndex_;
		int firstVisibleItemIndex_;
		int maxVisibleItems_;
		bool autoScrollEnabled_;
		bool IsCenteredText_;
		Drawing::RectangleI itemsRect_;
		Drawing::SizeI itemAreaSize_;
		
		std::vector<ListItem*> items_;

		SelectedIndexChangedEvent selectedIndexChangedEvent_;

		ScrollBar *scrollBar_;
	};

	class OSHGUI_EXPORT ListItem
	{
	public:
		virtual ~ListItem() = default;

		virtual const Misc::UnicodeString& GetItemText() const = 0;
	};

	class OSHGUI_EXPORT StringListItem : public ListItem
	{
	public:
		StringListItem(const Misc::UnicodeString&text);

		virtual const Misc::UnicodeString& GetItemText() const override;

	protected:
		Misc::UnicodeString text;
	};
}

#endif