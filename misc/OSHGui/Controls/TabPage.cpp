/*
 * OldSchoolHack GUI
 *
 * by KN4CK3R https://www.oldschoolhack.me/
 *
 * See license in OSHGui.hpp
 */

#include "TabPage.hpp"
#include "TabControl.hpp"
#include "../Misc/Exceptions.hpp"

namespace OSHGui
{
	//---------------------------------------------------------------------------
	//Constructor
	//---------------------------------------------------------------------------
	TabPage::TabPage()
		: button_(nullptr)
	{
		type_ = ControlType::TabPage;
	
		containerPanel_ = new Panel();
		containerPanel_->SetLocation(Drawing::PointI(2, 2));
		containerPanel_->SetBackColor(Drawing::Color::Empty());
		AddSubControl(containerPanel_);
		
		//ApplyStyle(Application::Instance().GetStyle());
	}
	//---------------------------------------------------------------------------
	//Getter/Setter
	//---------------------------------------------------------------------------
	void TabPage::SetSize(const Drawing::SizeI &size)
	{
		Control::SetSize(size);

		containerPanel_->SetSize(size.InflateEx(-4, -4));
	}
	//---------------------------------------------------------------------------
	void TabPage::SetParent(Control *parent)
	{
		#ifndef OSHGUI_DONTUSEEXCEPTIONS
		if (parent == nullptr)
		{
			throw Misc::ArgumentNullException("parent");
		}
		if (parent->GetType() != ControlType::TabControl)
		{
			throw Misc::ArgumentException("parent");
		}
		#endif
	
		Panel::SetParent(parent);
	}
	void TabPage::SetBackGround(const Drawing::ImagePtr & image)
	{
		image_ = image;

		Invalidate();
	}
	//---------------------------------------------------------------------------
	void TabPage::SetText(const Misc::UnicodeString &text)
	{
		if (button_)
		{
			button_->SetText(text);
		}

		text_ = text;

		Invalidate();
	}
	//---------------------------------------------------------------------------
	const Misc::UnicodeString& TabPage::GetText() const
	{
		return text_;
	}
	void TabPage::SetButtonImage(const Drawing::ImagePtr & image, const Drawing::ImagePtr & imageFocus)
	{
		if (button_)
		{
			button_->SetButtonImage(image, imageFocus);
		}
		Buttonimage_ = image;
		ButtonimageFocused_ = imageFocus;
		Invalidate();
	}
	//---------------------------------------------------------------------------
	const std::deque<Control*>& TabPage::GetControls() const
	{
		return containerPanel_->GetControls();
	}
	//---------------------------------------------------------------------------
	//Runtime-Functions
	//---------------------------------------------------------------------------
	void TabPage::AddControl(Control *control)
	{
		containerPanel_->AddControl(control);
	}
	//---------------------------------------------------------------------------
	void TabPage::RemoveControl(Control *control)
	{
		containerPanel_->RemoveControl(control);
	}
	//---------------------------------------------------------------------------
	void TabPage::DrawSelf(Drawing::RenderContext &context)
	{
		Control::DrawSelf(context);

		containerPanel_->Render();
	}
	//---------------------------------------------------------------------------
	void TabPage::PopulateGeometry()
	{
		using namespace Drawing;

		Graphics g(*geometry_);

		if (image_)
		{
			g.DrawImage(image_, Color::White(), PointF(0, 0), RectangleF(PointF(0, 0), GetSize()));
		}
		else
		{
			if (!parent_->GetBackColor().IsTranslucent())
			{
				g.FillRectangle(parent_->GetBackColor() + Color::FromARGB(0, 32, 32, 32), PointF(0, 0), GetSize());
				g.FillRectangleGradient(ColorRectangle(parent_->GetBackColor(), parent_->GetBackColor() - Color::FromARGB(0, 20, 20, 20)), PointF(1, 1), GetSize() - SizeF(2, 2));
			}
		}

	}
	//---------------------------------------------------------------------------
}
