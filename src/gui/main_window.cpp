#include "main_window.h"

#include <QCloseEvent>
#include <QComboBox>
#include <QDate>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QString>
#include <QStringList>
#include <QVBoxLayout>
#include <QWidget>

#include <string>
#include <filesystem>
#include <cstddef>
#include <vector>

#include "music/factory/catalog_loader.h"

namespace {

const char* const data_file = "catalog.txt";

} // namespace

// Creates the window and its widgets.
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("Music Catalog");
    resize(900, 520);

    QWidget* central = new QWidget(this);

    // Puts the text and genre filters on top.
    filterEdit_ = new QLineEdit(central);
    filterEdit_->setPlaceholderText("Part of the title or the artist");

    genreBox_ = new QComboBox(central);
    for (int i = static_cast<int>(music::Genre::pop); i <= static_cast<int>(music::Genre::other);
         ++i) {
        genreBox_->addItem(QString::fromStdString(music::to_string(static_cast<music::Genre>(i))),
                           i);
    }
    genreBox_->addItem("any", -1);
    genreBox_->setCurrentIndex(genreBox_->findText("any"));

    QHBoxLayout* filterRow = new QHBoxLayout;
    filterRow->addWidget(new QLabel("Filter:", central));
    filterRow->addWidget(filterEdit_);
    filterRow->addWidget(new QLabel("Genre:", central));
    filterRow->addWidget(genreBox_);

    // Makes the buttons for the two lists.
    QPushButton* addButton = new QPushButton("Add track", central);
    QPushButton* newPlaylistButton = new QPushButton("Add playlist", central);
    QPushButton* dropPlaylistButton = new QPushButton("Delete playlist", central);
    QPushButton* addToButton = new QPushButton("Add to playlist", central);
    QPushButton* removeButton = new QPushButton("Remove from playlist", central);
    QPushButton* deleteButton = new QPushButton("Delete track", central);
    QPushButton* playButton = new QPushButton("Play", central);

    QHBoxLayout* buttonRow = new QHBoxLayout;
    buttonRow->addWidget(addButton);
    buttonRow->addWidget(newPlaylistButton);
    buttonRow->addWidget(dropPlaylistButton);
    buttonRow->addWidget(addToButton);
    buttonRow->addWidget(removeButton);
    buttonRow->addWidget(deleteButton);
    buttonRow->addWidget(playButton);
    buttonRow->addStretch();

    // Shows all tracks on the left.
    trackList_ = new QListWidget(central);

    QVBoxLayout* leftColumn = new QVBoxLayout;
    leftColumn->addWidget(new QLabel("Tracks", central));
    leftColumn->addWidget(trackList_);

    // Shows the playlists and their items.
    playlistBox_ = new QComboBox(central);
    playlistItems_ = new QListWidget(central);
    durationLabel_ = new QLabel(central);

    QVBoxLayout* rightColumn = new QVBoxLayout;
    rightColumn->addWidget(new QLabel("Playlists", central));
    rightColumn->addWidget(playlistBox_);
    rightColumn->addWidget(playlistItems_);
    rightColumn->addWidget(durationLabel_);

    QHBoxLayout* listRow = new QHBoxLayout;
    listRow->addLayout(leftColumn, 2);
    listRow->addLayout(rightColumn, 1);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->addLayout(filterRow);
    mainLayout->addLayout(buttonRow);
    mainLayout->addLayout(listRow);
    setCentralWidget(central);

    // Shows the track total and the play count.
    countLabel_ = new QLabel(this);
    playsLabel_ = new QLabel(this);
    statusBar()->addPermanentWidget(countLabel_);
    statusBar()->addPermanentWidget(playsLabel_);

    connect(filterEdit_, &QLineEdit::textChanged, this, &MainWindow::refreshTracks);
    connect(genreBox_, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &MainWindow::refreshTracks);
    connect(trackList_, &QListWidget::currentRowChanged, this, &MainWindow::updatePlays);
    connect(playlistBox_, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &MainWindow::refreshPlaylistItems);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addTrack);
    connect(newPlaylistButton, &QPushButton::clicked, this, &MainWindow::addPlaylist);
    connect(dropPlaylistButton, &QPushButton::clicked, this, &MainWindow::deletePlaylist);
    connect(addToButton, &QPushButton::clicked, this, &MainWindow::addToPlaylist);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeFromPlaylist);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteTrack);
    connect(playButton, &QPushButton::clicked, this, &MainWindow::playSelected);

    openCatalog();
    refreshPlaylists();
    refreshTracks();
    updatePlays();
}

// Opens the saved catalog or makes demo data.
void MainWindow::openCatalog()
{
    if (!std::filesystem::exists(data_file)) {
        fillDemoData();
        return;
    }

    try {
        music::CatalogLoader loader(catalog_);
        loader.load(data_file);
    } catch (const music::CatalogError& error) {
        QMessageBox::warning(this, "Load", QString::fromStdString(error.what()));
        fillDemoData();
    }
}

// Saves the catalog before closing.
void MainWindow::closeEvent(QCloseEvent* event)
{
    try {
        music::CatalogLoader loader(catalog_);
        loader.save(data_file);
    } catch (const music::CatalogError& error) {
        QMessageBox::warning(this, "Save", QString::fromStdString(error.what()));
    }

    QMainWindow::closeEvent(event);
}

// Fills the catalog with demo data.
void MainWindow::fillDemoData()
{
    std::shared_ptr<music::Artist> queen = catalog_.add_artist("Queen", "UK");
    std::shared_ptr<music::Artist> daft = catalog_.add_artist("Daft Punk", "France");

    // Keeps the curator in the catalog as an artist.
    std::shared_ptr<music::Curator> curator =
        std::make_shared<music::Curator>("Anna Kowalska", "Poland", "akowalska");
    catalog_.add_entity(curator);

    std::shared_ptr<music::Track> rhapsody =
        catalog_.add_track("Bohemian Rhapsody", queen->id(), 355, 1975, music::Genre::rock);
    std::shared_ptr<music::Track> stopMe =
        catalog_.add_track("Don't Stop Me Now", queen->id(), 209, 1978, music::Genre::rock);
    std::shared_ptr<music::Track> moreTime =
        catalog_.add_track("One More Time", daft->id(), 320, 2000, music::Genre::electronic);
    std::shared_ptr<music::Track> lucky =
        catalog_.add_track("Get Lucky", daft->id(), 248, 2013, music::Genre::pop);

    std::shared_ptr<music::Album> opera =
        catalog_.add_album("A Night at the Opera", queen->id(), 1975);
    opera->add_track(rhapsody);
    opera->add_track(stopMe);

    std::shared_ptr<music::Album> discovery = catalog_.add_album("Discovery", daft->id(), 2001);
    discovery->add_track(moreTime);

    std::shared_ptr<music::Playlist> mix = catalog_.add_playlist("My mix", curator->id());
    mix->add_item(*rhapsody);
    mix->add_item(*moreTime);
    mix->add_item(*lucky);
}

// Shows the tracks that pass the filter.
void MainWindow::refreshTracks()
{
    trackList_->clear();

    const QString text = filterEdit_->text().trimmed().toLower();
    const int wanted = genreBox_->currentData().toInt(); // Means any genre.

    for (const std::shared_ptr<music::Track>& track : catalog_.tracks().all()) {
        if (wanted >= 0 && static_cast<int>(track->genre()) != wanted) {
            continue;
        }

        QString artist = "Unknown";
        const std::shared_ptr<music::Artist> found = catalog_.artists().find(track->artist_id());
        if (found) {
            artist = QString::fromStdString(found->title());
        }

        const QString title = QString::fromStdString(track->title());
        if (!text.isEmpty() && !title.toLower().contains(text) &&
            !artist.toLower().contains(text)) {
            continue;
        }

        QString line = artist + " - " + title + " (" +
                       QString::fromStdString(music::format_duration(track->duration())) + ")";
        QListWidgetItem* item = new QListWidgetItem(line);
        item->setData(Qt::UserRole, track->id());
        trackList_->addItem(item);
    }

    if (trackList_->count() > 0) {
        trackList_->setCurrentRow(0);
    }
    updateCount();
}

// Shows the playlist names.
void MainWindow::refreshPlaylists()
{
    playlistBox_->blockSignals(true);
    playlistBox_->clear();
    for (const std::shared_ptr<music::Playlist>& playlist : catalog_.playlists().all()) {
        playlistBox_->addItem(QString::fromStdString(playlist->title()), playlist->id());
    }
    playlistBox_->blockSignals(false);

    refreshPlaylistItems();
}

// Shows the items of the current playlist.
void MainWindow::refreshPlaylistItems()
{
    playlistItems_->clear();

    const std::shared_ptr<music::Playlist> playlist = selectedPlaylist();
    if (!playlist) {
        durationLabel_->setText("Total: 0:00");
        return;
    }

    for (const music::PlaylistItem& entry : playlist->items()) {
        const QString line = QString::fromStdString(entry.title) + " (" +
                             QString::fromStdString(music::format_duration(entry.duration)) + ")";
        playlistItems_->addItem(line);
    }

    durationLabel_->setText(
        "Total: " + QString::fromStdString(music::format_duration(playlist->total_duration())));
}

// Shows the track count.
void MainWindow::updateCount()
{
    countLabel_->setText(QString("Tracks: %1 of %2")
                             .arg(trackList_->count())
                             .arg(static_cast<int>(catalog_.tracks().size())));
}

// Shows the play count of the track.
void MainWindow::updatePlays()
{
    const std::shared_ptr<music::Track> track = selectedTrack();
    if (!track) {
        playsLabel_->setText("Plays: -");
        return;
    }
    playsLabel_->setText(QString("Plays: %1").arg(track->plays()));
}

// Finds the selected track.
std::shared_ptr<music::Track> MainWindow::selectedTrack()
{
    const QListWidgetItem* item = trackList_->currentItem();
    if (!item) {
        return nullptr;
    }
    return catalog_.tracks().find(item->data(Qt::UserRole).toUInt());
}

// Finds the selected playlist.
std::shared_ptr<music::Playlist> MainWindow::selectedPlaylist()
{
    if (playlistBox_->count() == 0 || playlistBox_->currentIndex() < 0) {
        return nullptr;
    }
    return catalog_.playlists().find(playlistBox_->currentData().toUInt());
}

// Asks for a new track and adds it.
void MainWindow::addTrack()
{
    bool ok = false;
    const QString title = QInputDialog::getText(this, "Add track", "Title:", QLineEdit::Normal,
                                                QString(), &ok);
    if (!ok || title.trimmed().isEmpty()) {
        return;
    }

    const int seconds = QInputDialog::getInt(this, "Add track", "Duration in seconds:", 180, 1,
                                             86400, 1, &ok);
    if (!ok) {
        return;
    }

    const int yearValue = QInputDialog::getInt(this, "Add track", "Year:", QDate::currentDate().year(),
                                               1900, 2100, 1, &ok);
    if (!ok) {
        return;
    }

    // Offers the existing artists and accepts a new name.
    QStringList names;
    std::vector<music::Id> ids;
    for (const std::shared_ptr<music::Artist>& artist : catalog_.artists().all()) {
        names.append(QString::fromStdString(artist->title()));
        ids.push_back(artist->id());
    }

    const QString chosen =
        QInputDialog::getItem(this, "Add track", "Artist:", names, 0, true, &ok);
    if (!ok) {
        return;
    }
    const QString artistName = chosen.trimmed();
    if (artistName.isEmpty()) {
        QMessageBox::information(this, "Add track", "The artist name cannot be empty.");
        return;
    }

    try {
        music::Id artist_id = music::invalid_id;
        const int index = names.indexOf(artistName);
        if (index >= 0) {
            artist_id = ids[static_cast<std::size_t>(index)];
        } else {
            // Stores the new artist so it can be chosen next time.
            artist_id = catalog_.add_artist(artistName.toStdString(), "")->id();
        }

        const int wanted = genreBox_->currentData().toInt();
        const music::Genre genre =
            wanted >= 0 ? static_cast<music::Genre>(wanted) : music::Genre::other;
        const unsigned year = static_cast<unsigned>(yearValue);

        catalog_.add_track(title.toStdString(), artist_id, static_cast<music::Duration>(seconds),
                           year, genre);
        refreshTracks();
        updatePlays();
    } catch (const music::CatalogError& error) {
        QMessageBox::warning(this, "Error", QString::fromStdString(error.what()));
    }
}

// Asks for a new playlist and adds it.
void MainWindow::addPlaylist()
{
    bool ok = false;
    const QString title = QInputDialog::getText(this, "Add playlist", "Title:", QLineEdit::Normal,
                                                QString(), &ok);
    if (!ok || title.trimmed().isEmpty()) {
        return;
    }

    // The owner is chosen from the people stored in the catalog.
    QStringList names;
    std::vector<music::Id> ids;
    for (const std::shared_ptr<music::Artist>& artist : catalog_.artists().all()) {
        names.append(QString::fromStdString(artist->title()));
        ids.push_back(artist->id());
    }
    if (names.isEmpty()) {
        QMessageBox::information(this, "Add playlist",
                                 "Add an artist first: a playlist needs an owner.");
        return;
    }

    const QString ownerName =
        QInputDialog::getItem(this, "Add playlist", "Owner:", names, 0, false, &ok);
    if (!ok) {
        return;
    }

    try {
        const std::shared_ptr<music::Playlist> playlist = catalog_.add_playlist(
            title.trimmed().toStdString(),
            ids[static_cast<std::size_t>(names.indexOf(ownerName))]);
        refreshPlaylists();
        const int index = playlistBox_->findData(playlist->id());
        if (index >= 0) {
            playlistBox_->setCurrentIndex(index);
        }
    } catch (const music::CatalogError& error) {
        QMessageBox::warning(this, "Error", QString::fromStdString(error.what()));
    }
}

// Deletes the selected playlist after confirmation.
void MainWindow::deletePlaylist()
{
    const std::shared_ptr<music::Playlist> playlist = selectedPlaylist();
    if (!playlist) {
        QMessageBox::information(this, "Delete playlist", "There is no playlist.");
        return;
    }

    const QString name = QString::fromStdString(playlist->title());
    const QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Delete playlist", "Delete the playlist \"" + name + "\"?");
    if (answer != QMessageBox::Yes) {
        return;
    }

    try {
        catalog_.playlists().remove(playlist->id());
        refreshPlaylists();
    } catch (const music::CatalogError& error) {
        QMessageBox::warning(this, "Error", QString::fromStdString(error.what()));
    }
}

// Adds the selected track to the playlist.
void MainWindow::addToPlaylist()
{
    const std::shared_ptr<music::Track> track = selectedTrack();
    if (!track) {
        QMessageBox::information(this, "Add to playlist", "Select a track first.");
        return;
    }

    const std::shared_ptr<music::Playlist> playlist = selectedPlaylist();
    if (!playlist) {
        QMessageBox::information(this, "Add to playlist", "There is no playlist.");
        return;
    }

    playlist->add_item(*track);
    refreshPlaylistItems();
}

// Removes the selected item from the playlist.
void MainWindow::removeFromPlaylist()
{
    const std::shared_ptr<music::Playlist> playlist = selectedPlaylist();
    const QListWidgetItem* item = playlistItems_->currentItem();
    if (!playlist || !item) {
        QMessageBox::information(this, "Remove from playlist", "Select a playlist item first.");
        return;
    }

    const int row = playlistItems_->row(item);
    const std::vector<music::PlaylistItem>& entries = playlist->items();
    if (row < 0 || row >= static_cast<int>(entries.size())) {
        return;
    }

    playlist->remove_item(entries[row].track_id);
    refreshPlaylistItems();
}

// Deletes the selected track.
void MainWindow::deleteTrack()
{
    const std::shared_ptr<music::Track> track = selectedTrack();
    if (!track) {
        QMessageBox::information(this, "Delete track", "Select a track first.");
        return;
    }

    catalog_.tracks().remove(track->id());
    refreshTracks();
    updatePlays();
}

// Counts one playback of the selected track.
void MainWindow::playSelected()
{
    const std::shared_ptr<music::Track> track = selectedTrack();
    if (!track) {
        QMessageBox::information(this, "Play", "Select a track first.");
        return;
    }

    music::mark_played(*track);
    updatePlays();
    statusBar()->showMessage(QString("Playing: %1").arg(QString::fromStdString(track->title())),
                             3000);
}
