#pragma once

#include <QMainWindow>

#include <memory>

#include "music/catalog/catalog.h"

class QCloseEvent;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;

/// Main window of the music catalog.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void addTrack();
    void addPlaylist();
    void deletePlaylist();
    void addToPlaylist();
    void removeFromPlaylist();
    void deleteTrack();
    void playSelected();

private:
    void openCatalog();
    void fillDemoData();
    void refreshTracks();
    void refreshPlaylists();
    void refreshPlaylistItems();
    void updateCount();
    void updatePlays();

    std::shared_ptr<music::Track> selectedTrack();
    std::shared_ptr<music::Playlist> selectedPlaylist();

    music::Catalog catalog_;

    QLineEdit* filterEdit_{nullptr};
    QComboBox* genreBox_{nullptr};
    QListWidget* trackList_{nullptr};
    QComboBox* playlistBox_{nullptr};
    QListWidget* playlistItems_{nullptr};
    QLabel* durationLabel_{nullptr};
    QLabel* countLabel_{nullptr};
    QLabel* playsLabel_{nullptr};
};
