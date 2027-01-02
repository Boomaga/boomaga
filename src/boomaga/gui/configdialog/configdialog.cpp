/* BEGIN_COMMON_COPYRIGHT_HEADER
 * (c)LGPL2+
 *
 *
 * Copyright: 2012-2014 Boomaga team https://github.com/Boomaga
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


#include "configdialog.h"
#include "ui_configdialog.h"
#include "settings.h"
#include <QDebug>
#include <QFileDialog>

#ifdef MAC_UPDATER
#include "updater/updater.h"
#endif


/************************************************

 ************************************************/
ConfigDialog *ConfigDialog::createAndShow(QWidget *parent)
{
    ConfigDialog *instance = parent->findChild<ConfigDialog*>();

    if (!instance)
        instance = new ConfigDialog(parent);

    instance->loadSettings();
    instance->show();
    instance->raise();
    instance->activateWindow();
    instance->setAttribute(Qt::WA_DeleteOnClose);

    return instance;
}


/************************************************

 ************************************************/
ConfigDialog::ConfigDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ConfigDialog)
{
    ui->setupUi(this);
    restoreGeometry(settings->value(Settings::Preferences_Geometry).toByteArray());

    connect(ui->bookletGroupBox, SIGNAL(clicked(bool)),
            this, SLOT(bookletGroupBoxClicked(bool)));

    connect(ui->autoSaveDirBtn, SIGNAL(clicked()),
            this, SLOT(openAutoSaveDirDialog()));

#ifdef FLATPAK
    // There is no default directory in the sandbox, so ask for it when the user
    // turns autosaving on. A saved directory may be inaccessible, too.
    connect(ui->autoSaveGroupBox, &QGroupBox::clicked,
            this, [this](bool checked) {
                auto isUsable = [this]() {
                    const QString dir = expandHomeDir(ui->autoSaveDirEdit->text());
                    return !dir.isEmpty() && !isSandboxPrivatePath(dir);
                };

                if (!checked || isUsable())
                    return;

                openAutoSaveDirDialog();
                ui->autoSaveGroupBox->setChecked(isUsable());
            });
#endif

#if MAC_UPDATER
    ui->updateGroupBox->setVisible(true);
    connect(ui->updateNowBtn, &QPushButton::clicked,
            [this]() {
                Updater::sharedUpdater().checkForUpdatesInBackground();
                updateLastUpdateLbl();
            });

    updateLastUpdateLbl();
#else
    ui->updateGroupBox->setVisible(false);
#endif

}


/************************************************

 ************************************************/
ConfigDialog::~ConfigDialog()
{
    delete ui;
}


/************************************************

 ************************************************/
void ConfigDialog::updateLastUpdateLbl()
{
#ifdef MAC_UPDATER
    QDateTime date = Updater::sharedUpdater().lastUpdateCheckDate();
    QString s;
    if (!date.isNull())
        s = tr("Last check was %1", "Information about last update")
                .arg(date.toString(Qt::DefaultLocaleLongDate));
    else
        s = tr("Never checked", "Information about last update");

    ui->lastUpdateLbl->setText(s);
#endif
}


/************************************************

 ************************************************/
void ConfigDialog::done(int res)
{
    settings->setValue(Settings::Preferences_Geometry, saveGeometry());

    if (res)
        saveSettings();

    QDialog::done(res);
}


/************************************************

 ************************************************/
void ConfigDialog::bookletGroupBoxClicked(bool value)
{
    foreach (QWidget *widget, ui->bookletGroupBox->findChildren<QWidget*>())
    {
        widget->setEnabled(value);
    }
}


/************************************************

 ************************************************/
void ConfigDialog::loadSettings()
{
    ui->bookletGroupBox->setChecked(settings->value(Settings::SubBookletsEnabled).toBool());
    ui->bookletSheetsPerPageSpinBox->setValue(settings->value(Settings::SubBookletSize).toInt());

    ui->autoSaveGroupBox->setChecked(settings->value(Settings::AutoSave).toBool());
    ui->autoSaveDirEdit->setText(settings->value(Settings::AutoSaveDir).toString());
    ui->negativeMargins->setChecked(settings->value(Settings::AllowNegativeMargins).toBool());
    ui->rightToLeft->setChecked(settings->value(Settings::RightToLeft).toBool());

#ifdef MAC_UPDATER
   ui->updateGroupBox->setChecked(Updater::sharedUpdater().automaticallyChecksForUpdates());
#endif
}


/************************************************

 ************************************************/
void ConfigDialog::saveSettings()
{
    bool upadateProject = false;
    if (settings->value(Settings::SubBookletsEnabled).toBool() != ui->bookletGroupBox->isChecked())
    {
        upadateProject = true;
        settings->setValue(Settings::SubBookletsEnabled, ui->bookletGroupBox->isChecked());
    }

    if (settings->value(Settings::SubBookletSize).toInt() != ui->bookletSheetsPerPageSpinBox->value())
    {
        upadateProject = true;
        settings->setValue(Settings::SubBookletSize, ui->bookletSheetsPerPageSpinBox->value());
    }

    settings->setValue(Settings::AutoSave, ui->autoSaveGroupBox->isChecked());
    settings->setValue(Settings::AutoSaveDir, ui->autoSaveDirEdit->text());
    settings->setValue(Settings::AllowNegativeMargins, ui->negativeMargins->isChecked());

    if (settings->value(Settings::RightToLeft).toBool()  != ui->rightToLeft->isChecked())
        upadateProject = true;

    settings->setValue(Settings::RightToLeft, ui->rightToLeft->isChecked());

    if (upadateProject)
        project->update();

#ifdef MAC_UPDATER
    Updater::sharedUpdater().setAutomaticallyChecksForUpdates(
        ui->updateGroupBox->isChecked());
#endif
}


/************************************************

 ************************************************/
void ConfigDialog::openAutoSaveDirDialog()
{

    QString dir = expandHomeDir(ui->autoSaveDirEdit->text());
#ifdef FLATPAK
    // Paths inside the sandbox mean nothing to the file dialog of the host.
    if (dir.isEmpty() || isDocumentPortalPath(dir))
        dir = QDir::homePath();
#endif
    dir = QFileDialog::getExistingDirectory(this, tr("Select directory for saved jobs."), dir);
    if (!dir.isEmpty())
    {
        ui->autoSaveDirEdit->setText(shrinkHomeDir(dir));
    }
}
