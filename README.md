# <img src="src/boomaga/misc/images/mainicon/boomaga.svg" align="left" width="100" height="100">  <br> Boomaga      &nbsp;   ![Release](https://img.shields.io/github/v/release/Boomaga/boomaga)


[Homepage](https://boomaga.github.io) | 
[Screenshots](https://boomaga.github.io/screenshots/) | 
[Download](https://boomaga.github.io/download/)


  <a href="https://www.star-history.com/?repos=boomaga%2Fboomaga&type=date&legend=bottom-right">
    <picture>
      <source
        media="(prefers-color-scheme: dark)"
        srcset="https://api.star-history.com/chart?repos=boomaga/boomaga&type=date&theme=dark&legend=bottom-right"
      />
      <source
        media="(prefers-color-scheme: light)"
        srcset="https://api.star-history.com/chart?repos=boomaga/boomaga&type=date&legend=bottom-right"
      />
      <img
        alt="Star History Chart"
        src="https://api.star-history.com/chart?repos=boomaga/boomaga&type=date&legend=bottom-right"
        width="600"
      />
    </picture>
  </a>

[![Packaging status](https://repology.org/badge/vertical-allrepos/boomaga.svg?columns=3)](https://repology.org/project/boomaga/versions)

Often, these official packages host an earlier version. A later version is available for some distributions in https://github.com/Boomaga/boomaga/#installation.
Please contact your distribution's packagers to update the official package.

*We are looking for volunteers to help maintain this project.*


About the program
=================

Boomaga (**BOO**klet **MA**nager) is a virtual printer for viewing a document before printing it out using the
physical printer.

The program is very simple to work with. Running any program, click “print” and select “Boomaga” to
see in several seconds (CUPS takes some time to respond) the Boomaga window open. If you print out
one more document, it gets added to the previous one, and you can also print them out as one.

Regardless of whether your printer supports duplex printing or not, you would be able to easily print on
both sides of the sheet. If your printer does not support duplex printing, point this out in the settings,
and Booklet would ask you to turn over the pages half way through printing your document.

The program can also help you get your documents prepared a bit before printing. At this stage
Boomaga makes it possible to:
* Paste several documents together.
* Print several pages on one sheet.
    * 1, 2, 4, 8 pages per sheet
    * Booklet. Folding the sheets in two, you’ll get a book.

See [Features](Features.md) for a detailed description of document assembly, page layouts,
booklet and duplex printing, printer profiles, saved projects, and PDF export.

Boomaga is an open source project, see [License](#license). It would be more convenient to install the program from the package for your
distribution; you can access the list of the packages at [our site](https://github.com/Boomaga/boomaga); installation guide for Ubuntu-based distros is avabilable [here](https://github.com/Boomaga/boomaga/wiki/How-to-Install-Boomaga-in-LinuxMint-or-Ubuntu). You can also build the program from the sources; you can download the sources of the latest stable version [here](https://github.com/Boomaga/boomaga/archive/master.zip). 
The version for developers is available on our page at [GitHub](https://github.com/Boomaga/boomaga).

Address your preferences and error messages to our [Issue tracker](https://github.com/Boomaga/boomaga/issues).


Translations
============

Translations are managed on [Weblate](https://hosted.weblate.org/engage/boomaga/).
Join the project there to help translate Boomaga or improve an existing translation.

<a href="https://hosted.weblate.org/engage/boomaga/"><img src="https://hosted.weblate.org/widget/boomaga/horizontal-auto.svg" alt="Translation status"></a>


If you are sending a PR, after changing user-facing source strings or the AppStream metainfo, refresh the translation catalogs with:

```sh
scripts/update-translations.sh
```

Please don't send updated translations in a PR. Use weblate instead.


Why you may need it?
====================

Instance 1
----------

Think of all the times you were getting on paper something different than you expected. You may once
have forgotten to give the number of pages in the print box, or a document from your office program
did not fit the sheet. Boomaga makes possible previewing before actual printing to see the real way the
final version would look like.

Instance 2
----------

Let’s say you wish to print out and read a few documents in peace and quiet. The conventional printout
produces several A4 sheaves. They are awkward to read and store. Boomaga gets you one compact A5
booklet. It is more convenient to read than the A4 format and it fits snugly into a bookshelf and takes
much less paper.

Instance 3 (Don't try this at home)
-----------------------------------

You have an exam to take and you feel like you are all at sea. Boomaga offers a layout of 8 pages per
sheet (8Up) enabling you to print crib notes for your upcoming exam.

  **Disclaimer**
  The program developers give no guarantees and decline all responsibility for your failure or
  success.

How it Works
============

Boomaga is comprised of a backend for CUPS, and a graphic program for the viewing and editing of
documents.

A document printed out with Boomaga gets into CUPS. CUPS creates a PostScript file and passes it on
to the backend. In this instance this is a backend for Boomaga. The backend seeks out an active session
for the user who sends the document for getting printed. Via the D-Bus, it subsequently triggers the GUI
part of Boomaga (unless it already runs) and communicates to it the name of the PostScript file. GUI
scans the PostScript file and displays its content. Used for this purpose is the Ghostscript library.

Nothing works!
==============

Our backend-е for CUPS uses a search for user session; it is yet to be completely debugged and may
not work in some environments. Please, look through the error messages in CUPS logs, and send in
discovered bugs to [Issue tracker](https://github.com/Boomaga/boomaga/issues), or contact the developers.


Installation
===========

One simple solution is to install the program from the package manager of your distribution. You can also get the latest version from the following sources:

- For Ubuntu/Mint, use the Official PPA, as described [here](https://github.com/Boomaga/boomaga/wiki/How-to-Install-Boomaga-in-LinuxMint-or-Ubuntu#method-1--install-via-ppa).

- For Debian, please head over to the prebuilt .deb packages in [GitHub releases](https://github.com/Boomaga/boomaga/releases/latest).

- For Arch Linux, use the [AUR package](https://aur.archlinux.org/packages/boomaga), `yay -S boomaga`.

- For OpenSUSE, you can use this [unofficial build](https://build.opensuse.org/package/show/home:Sauerland:sane/boomaga) by Stephan Hemeier (Sauerland) for the latest version.

Should you wish to build the program from the sources, please refer to [INSTALL.txt](INSTALL.txt) for more information.


Adding Boomaga as a virtual printer
======================

Once the program has been installed, it’s time to add the virtual printer. Please note that this has to be
done only once. You don’t have to install the printer over again when updating the program.

Method 1:
---

Click on `Help --> Add Boomaga as virtual printer`.

Method 2:
---

Boomaga requires CUPS. On a systemd-based Linux distribution, enable and start it with:

```sh
sudo systemctl enable --now cups.service
```

Then add the Boomaga virtual printer:

```sh
sudo lpadmin -p Boomaga -E \
    -v boomaga:/ \
    -P /usr/share/ppd/boomaga/boomaga.ppd \
    -o printer-is-shared=false
```

CUPS may warn that printer drivers are deprecated. The warning is expected because Boomaga currently
uses a PPD-based virtual printer.


License
=======

Boomaga is licensed under the [GNU Lesser General Public License, version 2.1 or later](LICENSE).
A few files have a different license, see [NOTICE](NOTICE).

AI disclosure
=============

Boomaga is in development since 2013, and has been mostly developed by human beings. 
In 2026, Codex and Claude Code assisted port it to Qt6, and to fix some bugs.