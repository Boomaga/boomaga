/* BEGIN_COMMON_COPYRIGHT_HEADER
 * (c)LGPL2+
 *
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

#include "boomagatypes.h"
#include <QDebug>
#include <QDir>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QStorageInfo>
#include <QUuid>

/************************************************

 ************************************************/
QString flipTypeToStr(FlipType value)
{
    switch (value)
    {
    case FlipType::LongEdge:    return "LongEdge";
    case FlipType::ShortEdge:   return "ShortEdge";
    }
    return "";
}


/************************************************

 ************************************************/
FlipType strToFlipType(const QString &str)
{
    QString s = str.toUpper();
    if (s.contains("SHORT"))    return FlipType::ShortEdge;
    return FlipType::LongEdge;
}


/************************************************

 ************************************************/
QString duplexTypeToStr(DuplexType value)
{
    switch (value)
    {
    case DuplexAuto:          return "Auto";
    case DuplexManual:        return "Manual";
    case DuplexManualReverse: return "ManualReverse";
    }
    return "";
}


/************************************************

 ************************************************/
DuplexType strToDuplexType(const QString &str)
{
    QString s = str.toUpper();
    if (s == "AUTO")        return DuplexAuto;
    if (s == "MANUAL")      return DuplexManual;
    return DuplexManualReverse;
}


/************************************************

 ************************************************/
QString colorModeToStr(ColorMode value)
{
    switch (value)
    {
    case ColorModeAuto:         return "Auto";
    case ColorModeGrayscale:    return "Grayscale";
    case ColorModeColor:        return "Color";
    }
    return "";
}


/************************************************

 ************************************************/
ColorMode strToColorMode(const QString &str)
{
    QString s = str.toUpper();
    if (s == "GRAYSCALE")  return ColorModeGrayscale;
    if (s == "GRAY")       return ColorModeGrayscale;
    if (s == "COLOR")      return ColorModeColor;
    return ColorModeAuto;
}


/************************************************

 ************************************************/
QString safeFileName(const QString &str)
{
    QString res = str;
    res.replace('|', "-");
    res.replace('/', "-");
    res.replace('\\', "-");
    res.replace(':', "-");
    res.replace('*', "-");
    res.replace('?', "-");
    return res;
}


/************************************************

 ************************************************/
QString expandHomeDir(const QString &fileName)
{
    QString res = fileName;

    if (res.startsWith("~"))
        res.replace("~", QDir::homePath());

    return res;
}


/************************************************

 ************************************************/
QString shrinkHomeDir(const QString &fileName)
{
    QString res = fileName;

    if (res.startsWith(QDir::homePath()))
        res.replace(QDir::homePath(), "~");

    return res;

}


/************************************************
 *
 ************************************************/
QString boomagaChacheDir()
{
    QString res = QStandardPaths::writableLocation(QStandardPaths::GenericCacheLocation);
    res = expandHomeDir(res);
    return res;
}


/************************************************
 *
 ************************************************/
bool isSandboxPrivatePath(const QString &path)
{
    static const bool sandboxed = QFileInfo::exists("/.flatpak-info");
    if (!sandboxed)
        return false;

    // Directories which aren't shared with the host are on a tmpfs.
    QFileInfo fi(path);
    while (!fi.exists() && !fi.isRoot())
        fi.setFile(fi.absolutePath());

    return QStorageInfo(fi.absoluteFilePath()).fileSystemType() == "tmpfs";
}


/************************************************
 *
 ************************************************/
bool isDocumentPortalPath(const QString &path)
{
    static const QRegularExpression re("^/run/(user/[0-9]+|flatpak)/doc/");
    return re.match(path).hasMatch();
}


/************************************************
 *
 ************************************************/
void mustOpenFile(const QString &fileName, QFile *file)
{
    QFileInfo fi(fileName);

    if (fi.filePath().isEmpty())
        throw BoomagaError(QObject::tr("I can't open file \"%1\" (Empty file name)",
                                       "Error message. %1 is a file name")
                           .arg(fi.filePath()));

    if (!fi.exists())
        throw BoomagaError(QObject::tr("I can't open file \"%1\" (No such file or directory)",
                                       "Error message. %1 is a file name")
                           .arg(fi.filePath()));

    if (!fi.isReadable())
        throw BoomagaError(QObject::tr("I can't open file \"%1\" (Access denied)",
                                       "Error message. %1 is a file name")
                           .arg(fi.filePath()));


    file->setFileName(fileName);
    if(!file->open(QFile::ReadOnly))
        throw BoomagaError(QObject::tr("I can't open file \"%1\"",
                                       "Error message. %1 is a file name")
                           .arg(fi.filePath()) +
                           "\n" + file->errorString());
}


/************************************************
 *
 ************************************************/
QString appUUID()
{
    static QString res = "boomaga-" + QUuid::createUuid().toString().mid(1, 36);
    return res;
}


/************************************************
 *
 ************************************************/
QString genTmpFileName(const QString &suffix)
{
    static QAtomicInt num = 1;

    return QString("%1%2%3_%4%5")
            .arg(boomagaChacheDir())
            .arg(QDir::separator())
            .arg(appUUID())
            .arg(num.fetchAndAddRelaxed(1), 3, 10, QChar('0'))
            .arg(suffix);
}
