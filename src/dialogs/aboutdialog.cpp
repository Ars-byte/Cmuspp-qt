#include "aboutdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("About CMUS++");
    setFixedSize(400, 240);

    QVBoxLayout *lay = new QVBoxLayout(this);
    lay->setSpacing(10);
    lay->setContentsMargins(20, 20, 20, 16);
    lay->setAlignment(Qt::AlignCenter);

    // Title
    QLabel *title = new QLabel("CMUS++");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 26px; font-weight: 600;");
    lay->addWidget(title);

    // Version
    QLabel *ver = new QLabel("Version 1.0.3");
    ver->setAlignment(Qt::AlignCenter);
    ver->setStyleSheet("font-size: 13px; color: gray;");
    lay->addWidget(ver);

    // Description
    QLabel *desc = new QLabel(
        "A minimal music player with a Qt GUI.\n"
        "Browse your library, view album covers,\n"
        "and customize the appearance with themes.");
    desc->setAlignment(Qt::AlignCenter);
    desc->setWordWrap(true);
    lay->addWidget(desc);

    // Author / date
    QLabel *author = new QLabel("Founded March 2026 by Ars-byte");
    author->setAlignment(Qt::AlignCenter);
    author->setStyleSheet("color: gray; font-size: 11px;");
    lay->addWidget(author);

    // Credits
    QLabel *credits = new QLabel("Built with Qt 5 (QWidgets + QMediaPlayer)");
    credits->setAlignment(Qt::AlignCenter);
    credits->setStyleSheet("font-size: 10px; color: #888;");
    lay->addWidget(credits);

    lay->addSpacing(4);

    QPushButton *okBtn = new QPushButton("OK");
    okBtn->setFixedWidth(80);
    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);

    QHBoxLayout *btnLay = new QHBoxLayout;
    btnLay->addStretch();
    btnLay->addWidget(okBtn);
    btnLay->addStretch();
    lay->addLayout(btnLay);
}
