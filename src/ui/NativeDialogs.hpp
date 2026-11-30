#pragma once

#include <QString>

class QWidget;

namespace NativeDialogs {

enum class Answer {
    Yes,
    No,
    Cancel
};

Answer askYesNoCancel (QWidget* parent, const QString& title, const QString& text);

}
