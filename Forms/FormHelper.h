#pragma once

#include <string>
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace msclr::interop;

namespace FormUtils
{
    // Color Palette hien dai phong cach Web (Tailwind Slate / Indigo / Emerald)
    inline Color ColorDarkBg()      { return Color::FromArgb(15, 23, 42); }    // #0F172A - Slate 900
    inline Color ColorNavActive()   { return Color::FromArgb(30, 41, 59); }    // #1E293B - Slate 800
    inline Color ColorNavHover()    { return Color::FromArgb(51, 65, 85); }    // #334155 - Slate 700
    inline Color ColorPrimary()     { return Color::FromArgb(37, 99, 235); }   // #2563EB - Blue 600
    inline Color ColorSuccess()     { return Color::FromArgb(16, 185, 129); }  // #10B981 - Emerald 500
    inline Color ColorDanger()      { return Color::FromArgb(239, 68, 68); }   // #EF4444 - Rose 500
    inline Color ColorWarning()     { return Color::FromArgb(245, 158, 11); }  // #F59E0B - Amber 500
    inline Color ColorPurple()      { return Color::FromArgb(124, 58, 237); }  // #7C3AED - Violet 600
    inline Color ColorContentBg()   { return Color::FromArgb(248, 250, 252); } // #F8FAFC - Slate 50
    inline Color ColorCardBg()      { return Color::White; }
    inline Color ColorBorder()      { return Color::FromArgb(226, 232, 240); } // #E2E8F0 - Slate 200
    inline Color ColorTextDark()    { return Color::FromArgb(15, 23, 42); }    // #0F172A
    inline Color ColorTextMuted()   { return Color::FromArgb(100, 116, 139); } // #64748B - Slate 500
    inline Color ColorTextLight()   { return Color::FromArgb(148, 163, 184); } // #94A3B8 - Slate 400

    // Chuyen std::string sang System::String^ (giai ma UTF-8 an toan)
    inline String^ ToClrString(const std::string &s)
    {
        if (s.empty()) return L"";
        cli::array<Byte>^ bytes = gcnew cli::array<Byte>((int)s.length());
        for (int i = 0; i < (int)s.length(); i++)
            bytes[i] = (Byte)s[i];
        return System::Text::Encoding::UTF8->GetString(bytes);
    }

    // Chuyen System::String^ sang std::string
    inline std::string ToStdString(String^ s)
    {
        if (String::IsNullOrWhiteSpace(s))
            return "";
        return marshal_as<std::string>(s->Trim());
    }

    // Dinh dang DataGridView theo phong cach Web Table hien dai
    inline void ApplyModernGridStyle(DataGridView^ dgv)
    {
        if (dgv == nullptr) return;
        dgv->BackgroundColor = Color::White;
        dgv->BorderStyle = BorderStyle::None;
        dgv->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
        dgv->GridColor = Color::FromArgb(226, 232, 240);
        dgv->EnableHeadersVisualStyles = false;
        dgv->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;

        dgv->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(241, 245, 249);
        dgv->ColumnHeadersDefaultCellStyle->ForeColor = Color::FromArgb(30, 41, 59);
        dgv->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
        dgv->ColumnHeadersDefaultCellStyle->Padding = System::Windows::Forms::Padding(8, 4, 8, 4);
        dgv->ColumnHeadersHeight = 38;
        dgv->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;

        dgv->RowTemplate->Height = 34;
        dgv->DefaultCellStyle->BackColor = Color::White;
        dgv->DefaultCellStyle->ForeColor = Color::FromArgb(15, 23, 42);
        dgv->DefaultCellStyle->SelectionBackColor = Color::FromArgb(219, 234, 254);
        dgv->DefaultCellStyle->SelectionForeColor = Color::FromArgb(30, 58, 138);
        dgv->DefaultCellStyle->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Regular);
        dgv->DefaultCellStyle->Padding = System::Windows::Forms::Padding(6, 2, 6, 2);

        dgv->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(248, 250, 252);
        dgv->AlternatingRowsDefaultCellStyle->SelectionBackColor = Color::FromArgb(219, 234, 254);
        dgv->AlternatingRowsDefaultCellStyle->SelectionForeColor = Color::FromArgb(30, 58, 138);

        dgv->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        dgv->MultiSelect = false;
        dgv->RowHeadersVisible = false;
    }

    // Dinh dang Button theo phong cach Web Button hien dai
    inline void ApplyModernButton(Button^ btn, Color bg, Color textCol)
    {
        if (btn == nullptr) return;
        btn->FlatStyle = FlatStyle::Flat;
        btn->FlatAppearance->BorderSize = 0;
        btn->BackColor = bg;
        btn->ForeColor = textCol;
        btn->Cursor = Cursors::Hand;
        btn->Font = gcnew Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
    }
}
