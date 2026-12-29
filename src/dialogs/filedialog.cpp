#include "ppltk.h"
#include "ppltk/dialog.h"
#include "ppltk/layout.h"

#include <pplib/core/dir.h>
#include <pplib/core/file.h>
#include <pplib/core/regex.h>
#include <pplib/core/stringfunctions.h>
#include <pplib/types/array.h>

#ifdef _WIN32
#include <windows.h>
#endif

namespace ppltk
{

FileDialog::FileDialog(ppltk::Window* parent, int width, int height, FileMode mode)
    : Dialog(parent, width, height, Dialog::None)
{
    custom_id = 0;
    my_state = DialogState::Open;
    pplib::String path = pplib::Dir::currentPath();
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    if (mode == FileMode::AnyFile) {
        setWindowTitle("Save file");
        setWindowIcon(wm->Toolbar.getDrawable(33));
    } else {
        setWindowTitle("Load file");
        setWindowIcon(wm->Toolbar.getDrawable(32));
    }

    ppltk::VBoxLayout* mainLayout = new ppltk::VBoxLayout();
    mainLayout->setContentsMargins(10, 4, 10, 4);
    mainLayout->setSpacing(8);

    // Path row
    ppltk::HBoxLayout* pathRow = new ppltk::HBoxLayout();
    pathRow->setSpacing(8);
    ppltk::Label* pathLabel = new ppltk::Label(0, 0, 80, 30, "Path:");
    pplib::grafix::Size text_size = pathLabel->font().measure(pplib::WideString(pathLabel->text()));
    pathLabel->setSize(text_size.width + 10, 30);
    pathLabel->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    pathRow->addWidget(pathLabel);

    path_lineinput = new ppltk::LineInput(0, 0, 200, 30, path);
    path_lineinput->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Fixed);
    path_lineinput->setEventHandler(this);
    pathRow->addWidget(path_lineinput, 1);
    mainLayout->addLayout(pathRow);

#ifdef _WIN32
    // Drives row
    ppltk::HBoxLayout* drivesRow = new ppltk::HBoxLayout();
    drivesRow->setSpacing(8);
    ppltk::Label* drivesLabel = new ppltk::Label(0, 0, 80, 30, "Drives:");
    text_size = drivesLabel->font().measure(pplib::WideString(drivesLabel->text()));
    drivesLabel->setSize(text_size.width + 10, 30);
    drivesLabel->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    drivesRow->addWidget(drivesLabel);

    drives_combobox = new ppltk::ComboBox(0, 0, 100, 30);
    drives_combobox->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    drives_combobox->setEventHandler(this);
    wchar_t* drives = new wchar_t[MAX_PATH * sizeof(wchar_t)]();
    if (drives != NULL && GetLogicalDriveStringsW(MAX_PATH * sizeof(wchar_t), drives) > 0) {
        int i = 0;
        while (drives[i] != 0) {
            pplib::WideString str(drives + i);
            drives_combobox->add(str);
            i += str.size() + 1;
        }
    }
    delete[] drives;
    drivesRow->addWidget(drives_combobox);
    drivesRow->addStretch();
    mainLayout->addLayout(drivesRow);
#endif

    // Directory and file lists
    ppltk::HBoxLayout* listsRow = new ppltk::HBoxLayout();
    listsRow->setSpacing(10);
    dir_list = new ppltk::ListWidget(0, 0, 240, 200);
    dir_list->setMinSize(160, 100);
    dir_list->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Maximum);
    dir_list->setEventHandler(this);
    listsRow->addWidget(dir_list, 1);

    file_list = new ppltk::ListWidget(0, 0, 320, 200);
    file_list->setMinSize(200, 100);
    file_list->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Maximum);
    file_list->setEventHandler(this);
    listsRow->addWidget(file_list, 2);
    mainLayout->addLayout(listsRow);

    // Filename row
    ppltk::HBoxLayout* filenameRow = new ppltk::HBoxLayout();
    filenameRow->setSpacing(8);
    ppltk::Label* filenameLabel = new ppltk::Label(0, 0, 80, 30, "Filename:");
    text_size = filenameLabel->font().measure(pplib::WideString(filenameLabel->text()));
    filenameLabel->setSize(text_size.width + 10, 30);
    filenameLabel->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    filenameRow->addWidget(filenameLabel);

    filename_lineinput = new ppltk::LineInput(0, 0, 200, 30);
    filename_lineinput->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Fixed);
    filename_lineinput->setEventHandler(this);
    filenameRow->addWidget(filename_lineinput, 1);
    mainLayout->addLayout(filenameRow);

    // Button row
    ppltk::HBoxLayout* buttonRow = new ppltk::HBoxLayout();
    ok_button = new ppltk::Button(0, 0, 160, 30, "OK", wm->Toolbar.getDrawable(24));
    ok_button->setMinSize(160, 30);
    ok_button->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    ok_button->setEventHandler(this);

    cancel_button = new ppltk::Button(0, 0, 160, 30, "Cancel", wm->Toolbar.getDrawable(25));
    cancel_button->setMinSize(160, 30);
    cancel_button->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    cancel_button->setEventHandler(this);

    buttonRow->addWidget(ok_button);
    buttonRow->addStretch();
    buttonRow->addWidget(cancel_button);
    mainLayout->addLayout(buttonRow);

    this->setLayout(mainLayout);
    setDirectory(path);
}

FileDialog::~FileDialog()
{
}

pplib::String FileDialog::directory() const
{
    pplib::String path = path_lineinput->text();
    path.trim();
    path.replace("//", "/");
#ifdef _WIN32
    path.replace("/", "\\");
    path.replace("\\\\", "\\");
#endif
    return path;
}

pplib::String FileDialog::filename() const
{
    pplib::String filename = directory() + "/" + pplib::String(filename_lineinput->text()).trimmed();
    filename.replace("//", "/");
#ifdef _WIN32
    filename.replace("/", "\\");
    filename.replace("\\\\", "\\");
#endif
    return filename;
}

FileDialog::DialogState FileDialog::state() const
{
    return my_state;
}

void FileDialog::setFilename(const pplib::String& filename)
{
    pplib::String filecopy = filename;
#ifdef _WIN32
    filecopy.replace("/", "\\");
    if (filecopy.len() < 3) filecopy = pplib::Dir::currentPath() + "\\" + filename;
    filecopy.replace("\\\\", "\\");
    if (filecopy.mid(1, 2) != ":\\") filecopy = pplib::Dir::currentPath() + "\\" + filename;
    filecopy.replace("\\\\", "\\");
#else
    filecopy.replace("\\", "/");
    if (filecopy.left(1) != "/") filecopy = pplib::Dir::currentPath() + "/" + filename;
    filecopy.replace("//", "/");
#endif

    pplib::String path = pplib::File::getPath(filecopy);
    pplib::String file = pplib::File::getFilename(filecopy);
    setDirectory(path);
    filename_lineinput->setText(file);
    file_list->setCurrentText(file);
}

void FileDialog::setDirectory(const pplib::String& path)
{
    pplib::DirEntry entry;
    pplib::String new_path = path.trimmed();
#ifdef _WIN32
    new_path.replace("/", "\\");
    if (new_path.len() == 2 && new_path.mid(1, 1) == ":") new_path += "\\";
#else
    new_path.replace("\\", "/");
#endif
    if (!pplib::File::tryStatFile(new_path, entry)) {
        return;
    }
    if (entry.isFile()) {
        setDirectory(pplib::File::getPath(new_path));
        return;
    }
    if (!entry.isDir()) return;

    bool is_root = false;
    pplib::String open_path = new_path;
#ifdef _WIN32
    pplib::String check_path = new_path;
    check_path.trimRight("\\");
    if (check_path.len() <= 2 && check_path.mid(1, 1) == ":") {
        is_root = true;
        open_path = check_path + "\\.";
    }
#else
    if (new_path == "/") is_root = true;
#endif

    pplib::Dir dir;
    if (!dir.tryOpen(open_path, pplib::Dir::Sort::FilenameIgnoreCase)) {
        printf("kann dir >>%s<< nicht oeffnen\n", (const char*)new_path);
        return;
    }
    dir_list->clear();
    file_list->clear();
    path_lineinput->setText(new_path);

    if (!is_root) {
        dir_list->add("..");
    }

    for (const auto& item : dir) {
        if (item.isDir() && item.Filename != "." && item.Filename != "..") {
            dir_list->add(item.Filename);
        } else if (item.isFile()) {
            if (matchFilter(item.Filename)) file_list->add(item.Filename);
        }
    }
}

void FileDialog::setFilter(const pplib::String& patternlist)
{
    filter.clear();
    pplib::Array a(patternlist, ",");
    for (size_t i = 0; i < a.size(); i++) {
        pplib::String pattern = a[i].trimmed();
        pplib::String regex = "^";
        while (pattern.notEmpty()) {
            pplib::String letter = pattern.left(1);
            pattern.chopLeft();
            if (letter == ".")
                regex += "\\.";
            else if (letter == "?")
                regex += ".";
            else if (letter == "*")
                regex += ".*?";
            else
                regex += letter;
        }
        regex += "$";

        filter.push_back(regex);
    }
}

bool FileDialog::matchFilter(const pplib::String& filename) const
{
    if (filter.empty()) return true;
    for (const auto& pattern : filter) {
        if (pplib::RegEx::match(pattern, filename, pplib::RegEx::Flags::CASELESS)) return true;
    }
    return false;
}

void FileDialog::mouseDblClickEvent(ppltk::MouseEvent* event)
{
    if (event->widget() == dir_list) {
        pplib::String new_path = dir_list->currentText();
        if (new_path == ".") return;
        if (new_path == "..") {
            new_path = pplib::String(path_lineinput->text()).trimmed();
            new_path.replace("\\", "/");
            pplib::Array token = pplib::StrTok(new_path, "/");
            try {
                token.pop();
#ifdef _WIN32
                new_path = token.implode("/") + "/";
#else
                new_path = "/" + token.implode("/");
#endif
                new_path.replace("//", "/");

                setDirectory(new_path);
            } catch (...) {
            }

        } else {
            new_path = pplib::String(path_lineinput->text()).trimmed();
            new_path.trimRight("/\\");
            new_path += "/" + dir_list->currentText().trimmed();
            setDirectory(new_path);
        }
        return;
    } else if (event->widget() == file_list) {
        pplib::String new_file = file_list->currentText();
        filename_lineinput->setText(new_file);
        my_state = DialogState::OK;
        ppltk::Event ev(ppltk::Event::Close);
        ev.setWidget(this);
        EventHandler::closeEvent(&ev);
        return;
    }
    Dialog::mouseDblClickEvent(event);
}

void FileDialog::mouseClickEvent(ppltk::MouseEvent* event)
{
    if (event->widget() == file_list) {
        pplib::String new_file = file_list->currentText();
        filename_lineinput->setText(new_file);
        return;
    } else if (event->widget() == ok_button) {
        my_state = DialogState::OK;
        ppltk::Event ev(ppltk::Event::Close);
        ev.setWidget(this);
        EventHandler::closeEvent(&ev);
        return;
    } else if (event->widget() == cancel_button) {
        my_state = DialogState::Aborted;
        ppltk::Event ev(ppltk::Event::Close);
        ev.setWidget(this);
        EventHandler::closeEvent(&ev);
        return;
    }
    Dialog::mouseClickEvent(event);
}

void FileDialog::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->widget() == file_list) {
        pplib::String new_file = file_list->currentText();
        filename_lineinput->setText(new_file);
    }
    Dialog::mouseDownEvent(event);
}

void FileDialog::closeEvent(ppltk::Event* event)
{
    my_state = DialogState::Aborted;
    ppltk::Event ev(ppltk::Event::Close);
    ev.setWidget(this);
    EventHandler::closeEvent(&ev);
}

void FileDialog::valueChangedEvent(ppltk::Event* event, int value)
{
#ifdef _WIN32
    if (event->widget() == drives_combobox) {
        pplib::String path = drives_combobox->currentText();
        dir_list->clear();
        file_list->clear();
        setDirectory(path);
    }
#endif
    Dialog::valueChangedEvent(event, value);
}

void FileDialog::keyDownEvent(ppltk::KeyEvent* event)
{
    if (event->widget() == path_lineinput) {
        if (event->key == ppltk::KeyEvent::KEY_RETURN) {
            pplib::String new_path = directory();
            setDirectory(new_path);
        }
    } else if (event->widget() == filename_lineinput) {
        if (event->key == ppltk::KeyEvent::KEY_RETURN) {
            my_state = DialogState::OK;
            ppltk::Event ev(ppltk::Event::Close);
            ev.setWidget(this);
            EventHandler::closeEvent(&ev);
            return;
        }
    }
}

} // namespace ppltk
