/* BEGIN_COMMON_COPYRIGHT_HEADER
 * (c)LGPL2+
 *
 * Copyright: 2012-2013 Boomaga team https://github.com/Boomaga
 * Authors:
 *   Alexander Sokoloff <sokoloff.a@gmail.com>
 *
 * This program or library is free software; you can redistribute it
 * and/or modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.

 * You should have received a copy of the GNU Lesser General
 * Public License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA
 *
 * END_COMMON_COPYRIGHT_HEADER */

#include "aboutdialog.h"
#include "ui_aboutdialog.h"
#include "translations/translatorsinfo/translatorsinfo.h"
#include <QDebug>
#include <QtCore/QDate>
#include <QPainter>


AboutDialog::AboutDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AboutDialog)
{
    ui->setupUi(this);

    QString css="<style TYPE='text/css'> "
                    "body { font-family: sans-serif;} "
                    ".name { font-size: 16pt; color: #DE7907; font-weight: bold;} "
                    ".ver { color: #D3D3D3; } "
                    "a { white-space: nowrap ;} "
                    "h2 { font-size: 10pt;} "
                    "li { line-height: 120%;} "
                    ".techInfoKey { white-space: nowrap ; margin: 0 20px 0 16px; } "
                "</style>"
            ;

    ui->iconLabel->setFixedSize(48, 48);
    ui->iconLabel->setScaledContents(true);
    ui->iconLabel->setPixmap(QPixmap(":/48/mainicon"));

    ui->nameLabel->setText(css + titleText());

    ui->aboutBrowser->setHtml(css + aboutText());
    ui->aboutBrowser->viewport()->setAutoFillBackground(false);

    ui->autorsBrowser->setHtml(css + authorsText());
    ui->autorsBrowser->viewport()->setAutoFillBackground(false);

    ui->thanksBrowser->setHtml(css + thanksText());
    ui->thanksBrowser->viewport()->setAutoFillBackground(false);

    ui->translationsBrowser->setHtml(css + translationsText());
    ui->translationsBrowser->viewport()->setAutoFillBackground(false);

}


/************************************************

 ************************************************/
AboutDialog::~AboutDialog()
{
    delete ui;
}


/************************************************
 *
 ************************************************/
void AboutDialog::paintEvent(QPaintEvent *)
{
    QRect rect(0, 0, this->width(), ui->nameLabel->pos().y() + ui->nameLabel->height() + ui->nameLabel->pos().y());
    QPainter painter(this);
    painter.fillRect(rect, QColor::fromRgb(0x404040));
}


/************************************************

 ************************************************/
QString AboutDialog::titleText() const
{
#ifdef GIT_BRANCH
    QString ver = QString("%1 %2 <a href='https://github.com/Boomaga/boomaga/commit/%3'>%3</a>")
            .arg(FULL_VERSION, GIT_BRANCH, GIT_COMMIT_HASH);
#else
    QString ver = QString("%1").arg(FULL_VERSION);
#endif
    return QString("<div class=name>%1</div><div class=ver>%2</div>")
                .arg("Boomaga")
                .arg(tr("Version: %1").arg(ver));
}


/************************************************

 ************************************************/
QString AboutDialog::aboutText() const
{
    return  QString("<br>%1<br><br><br>%2<hr>%3<p>%4").arg(
                tr("Boomaga provides a virtual printer for CUPS. This can be used for print preview or for print booklets."),
                tr("Copyright: %1-%2 %3").arg("2012", QDate::currentDate().toString("yyyy"), "Boomaga team"),

                tr("Homepage: %1").arg("<a href='http://boomaga.github.io'>http://boomaga.github.io</a>"),
                tr("License: %1").arg("<a href='https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html'>GNU Lesser General Public License version 2.1 or later</a>")
                );
}


/************************************************

 ************************************************/
QString AboutDialog::authorsText() const
{
    return QString("%1<p><b>%2</b><ul>%3</ul><p><a href='https://github.com/Boomaga/boomaga/graphs/contributors?all=1'>View all contributors</a><p>%4").arg(
                tr("Boomaga is developed by the <a %1>Boomaga Team</a> and <a %2>contributors</a> on GitHub.")
                    .arg(" href='https://github.com/orgs/Boomaga/people'")
                    .arg(" href='https://github.com/Boomaga/boomaga/graphs/contributors?all=1'"),
                tr("Contributors:"),
                "<li><a href='https://github.com/sokoloff'>Alexander Sokoloff</a></li>"
                "<li><a href='https://github.com/apandada1'>Archisman Panigrahi</a></li>"
                "<li><a href='https://github.com/ByDMA'>byDMA</a></li>"
                "<li><a href='https://github.com/carsonip'>Carson Ip</a></li>"
                "<li><a href='https://github.com/dtardon'>David Tardon</a></li>"
                "<li><a href='https://github.com/dthadi3'>dthadi3</a></li>"
                "<li><a href='https://github.com/famo'>famo</a></li>"
                "<li><a href='https://github.com/hoky24'>hoky24</a></li>"
                "<li><a href='https://github.com/abdurrahmanavci'>Abdurrahman AVCI</a></li>"
                "<li><a href='https://github.com/alecm'>Alec Moskvin</a></li>"
                "<li><a href='https://github.com/andreybondrov'>Andrey Bondrov</a></li>"
                "<li><a href='https://github.com/rominf'>rominf</a></li>"
                "<li><a href='https://github.com/richardllom'>Richard llom</a></li>"
                "<li><a href='https://github.com/XOlegator'>XOlegator</a></li>"
                "<li><a href='https://github.com/perezmeyer'>Lisandro Damián Nicanor Pérez Meyer</a></li>"
                "<li><a href='https://github.com/leonidborisenko'>Leonid Borisenko</a></li>"
                "<li><a href='https://github.com/vitovt'>vitovt</a></li>",
                tr("If you are interested in working with our development team, create a new issue on GitHub to <a %1>join us</a>.")
                    .arg(" href='https://github.com/Boomaga/boomaga/issues'")
                );
}


/************************************************

 ************************************************/
QString AboutDialog::thanksText() const
{
    return QString("%1<ul><li>%2</li><li>%3</li><li>%4</li><li>%5</li></ul>").arg(
                tr("Special thanks to:"),
                tr("%1 project (%2)").arg("CUPS", "http://www.cups.org"),
                tr("%1 (%2) - PDF rendering library, licensed under the GPL")
                    .arg("Poppler", "https://poppler.freedesktop.org"),
                //: %1 is the link URL, %2 the application name, %3 the designer and %4 the icon site.
                tr("<a href='%1'>%2 icon</a> designed by %3 from %4")
                    .arg("https://www.flaticon.com/free-icon/printer_216211", "Boomaga", "Prosymbols", "Flaticon"),
                tr("%1 (%2) - icons for application").arg("Icons8", "https://icons8.com/")
                );
}


/************************************************

 ************************************************/
QString AboutDialog::translationsText() const
{
    TranslatorsInfo translatorsInfo;
    return QString("%1<p><ul>%2</ul>").arg(
                tr("If you want to help translate, join the Boomaga translation team on <a %1>Weblate</a>.")
                    .arg(" href='https://hosted.weblate.org/engage/boomaga/'"),
                translatorsInfo.asHtml()
                );
}


