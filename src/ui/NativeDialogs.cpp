#include "ui/NativeDialogs.hpp"

#include <QWidget>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <QMessageBox>
#endif

namespace NativeDialogs {

Answer askYesNoCancel (QWidget* parent, const QString& title, const QString& text) {
#ifdef Q_OS_WIN
    const HWND owner = parent ? reinterpret_cast<HWND> (parent->window()->winId()) : nullptr;
    const int result = MessageBoxW (owner, reinterpret_cast<LPCWSTR> (text.utf16()), reinterpret_cast<LPCWSTR> (title.utf16()), MB_YESNOCANCEL | MB_ICONWARNING | MB_DEFBUTTON1 | MB_APPLMODAL);
    if (result == IDYES)
        return Answer::Yes;
    if (result == IDNO)
        return Answer::No;
    return Answer::Cancel;
#else
    QMessageBox box (QMessageBox::Warning, title, text, QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel, parent);
    box.setDefaultButton (QMessageBox::Yes);
    box.setEscapeButton (QMessageBox::Cancel);
    const int result = box.exec();
    if (result == QMessageBox::Yes)
        return Answer::Yes;
    if (result == QMessageBox::No)
        return Answer::No;
    return Answer::Cancel;
#endif
}

}
