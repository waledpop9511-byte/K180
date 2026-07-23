/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#ifndef OSHGUI_FORM_HPP
#define OSHGUI_FORM_HPP

#include "Control.hpp"

namespace OSHGui
{
	class Label;
	class Panel;

	/**
	 * Tritt ein, wenn die Form geschlossen werden soll.
	 */
	typedef Event<void(Control*, bool &canClose)> FormClosingEvent;
	typedef EventHandler<void(Control*, bool &canClose)> FormClosingEventHandler;

	/**
	 * Gibt Bezeichner an, die den Rückgabewert eines Dialogfelds angeben.
	 */
	enum class DialogResult
	{
		/**
		 * Der Rückgabewert des Dialogfelds ist Nothing.
		 */
		None,
		/**
		 * Der Rückgabewert des Dialogfelds ist OK (üblicherweise von der Schaltfläche OK gesendet).
		 */
		OK,
		/**
		 * Der Rückgabewert des Dialogfelds ist Cancel (üblicherweise von der Schaltfläche Abbrechen gesendet).
		 */
		Cancel,
		/**
		 * Der Rückgabewert des Dialogfelds ist Abort (üblicherweise von der Schaltfläche Abbrechen gesendet).
		 */
		Abort,
		/**
		 * Der Rückgabewert des Dialogfelds ist Retry (üblicherweise von der Schaltfläche Wiederholen gesendet).
		 */
		Retry,
		/**
		 * Der Rückgabewert des Dialogfelds ist Ignore (üblicherweise von der Schaltfläche Ignorieren gesendet).
		 */
		Ignore,
		/**
		 * Der Rückgabewert des Dialogfelds ist Yes (üblicherweise von der Schaltfläche Ja gesendet).
		 */
		Yes,
		/**
		 * Der Rückgabewert des Dialogfelds ist No (üblicherweise von der Schaltfläche Nein gesendet).
		 */
		No
	};

	/**
	 * Stellt ein Fenster dar, das die Benutzeroberfläche bildet.
	 */
	class OSHGUI_EXPORT Form : public Control
	{
		class CaptionBar;

	public:
		using Control::SetSize;

		/**
		 * Class constructor.
		 */
		Form();
		
		/**
		 * Ruft ab, ob die Form modal dargestellt wird.
		 *
		 * \return modal
		 */
		bool IsModal() const;
		/**
		 * Sets the height and width of the control.
		 *
		 * \param size
		 */
		virtual void SetSize(const Drawing::SizeI &size) override;
		/**
		 * Specifies the text.
		 *
		 * \param text
		 */
		void SetText(const Misc::UnicodeString &text);
		/**
		 * Gibt den Text zurück.
		 *
		 * \return the Text
		 */

		 /**
			 * dragging controller
			*
			* \param value
		 */
		void SetDragAble(bool value);

		/**
		 * Defines the picture shown in the form.
		 *
		 * \param image the image
		 */
		void SetFormImage(const Drawing::ImagePtr &image);
		
		void SetCloseButtonImage(Drawing::ImagePtr & image, Drawing::ImagePtr & imageFocus, Drawing::ImagePtr & imagePress);

		void SetCloseButtonEnabled(bool enabled);

		const Misc::UnicodeString& GetText() const;
		/**
		 * Sets the control's foreground color.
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
		 * Legt das DialogResult für das Fenster fest.
		 *
		 * \param result
		 */
		void SetDialogResult(DialogResult result);
		/**
		 * Ruft das DialogResult für das Fenster ab.
		 *
		 * \return dialogResult
		 */
		DialogResult GetDialogResult() const;
		/**
		 * Ruft das FormClosingEvent ab.
		 *
		 * \return formClosingEvent
		 */
		FormClosingEvent& GetFormClosingEvent();
		
		/**
		 * Displays the shape.
		 *
		 * \param instance the current instance of this form
		 */
		void Show(const std::shared_ptr<Form> &instance);
		/**
		 * Displays the shape modally.
		 *
		 * \param instance the current instance of this form
		 */
		void ShowDialog(const std::shared_ptr<Form> &instance);
		/**
		 * Displays the shape modally.
		 *
		 * \param instance the current instance of this form
		 * \param closeFunction this function is executed when the form is closed (can be 0)
		 */
		void ShowDialog(const std::shared_ptr<Form> &instance, const std::function<void()> &closeFunction);
		/**
		 * Schließt die Form.
		 */
		void Close();

		void AddControl(Control *control) override;
		void RemoveControl(Control* control) override;

		virtual void	 DrawSelf(Drawing::RenderContext &context) override;

	protected:
		virtual void PopulateGeometry() override;

	private:
		static const Drawing::PointI DefaultLocation;
		static const Drawing::SizeI DefaultSize;

		Drawing::ImagePtr image_;

		std::weak_ptr<Form> instance_;

		CaptionBar *captionBar_;
		Panel *containerPanel_;

		bool isModal_;
		FormClosingEvent formClosingEvent_;

		DialogResult dialogResult_;

		class CaptionBar : public Control
		{
			class CaptionBarButton : public Control
			{
			public:
				static const Drawing::SizeI DefaultSize;

				CaptionBarButton();

				void SetButtonImage(Drawing::ImagePtr & image, Drawing::ImagePtr & imageFocus, Drawing::ImagePtr & imagePress);

				virtual void CalculateAbsoluteLocation() override;

			protected:
				virtual void PopulateGeometry() override;

				virtual void OnMouseDown(const MouseMessage &mouse) override;
				virtual void OnMouseEnter(const MouseMessage &mouse) override;
				virtual void OnMouseLeave(const MouseMessage &mouse) override;

			private:
				static const Drawing::PointI DefaultCrossOffset;
				Drawing::ImagePtr image_;
				Drawing::ImagePtr imageNormal_;
				Drawing::ImagePtr imagePress_;
				Drawing::ImagePtr imageFocus_;
				Drawing::PointI crossAbsoluteLocation_;
			};

		public:
			static const int DefaultCaptionBarHeight = 31;

			CaptionBar();

			virtual void SetSize(const Drawing::SizeI &size) override;

			void SetText(const Misc::UnicodeString &text);
			const Misc::UnicodeString& GetText() const;
			virtual void SetForeColor(const Drawing::Color &color) override;
			void SetDragAble(bool value)		{ isDragAble_ = value; }
			CaptionBarButton* GetCloseButton() {
				return closeButton_;
			}

		protected:
			virtual void DrawSelf(Drawing::RenderContext &context) override;

			virtual void OnMouseDown(const MouseMessage &mouse) override;
			virtual void OnMouseMove(const MouseMessage &mouse) override;
			virtual void OnMouseUp(const MouseMessage &mouse) override;


		private:
			static const int DefaultButtonPadding = 6;
			static const Drawing::PointI DefaultTitleOffset;

			bool isDragAble_;
			bool drag_;
			Drawing::PointI dragStart_;

			Label *titleLabel_;
			CaptionBarButton *closeButton_;
		};
	};
}

#endif