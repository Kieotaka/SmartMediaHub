
-- Smart Media Hub database schema

CREATE TABLE IF NOT EXISTS media_files (
    id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    path TEXT NOT NULL UNIQUE,
    extension VARCHAR(20) NOT NULL,
    size BIGINT NOT NULL CHECK (size >= 0),
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS playlists (
    id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    description TEXT DEFAULT '',
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS playlist_items (
    playlist_id BIGINT NOT NULL
        REFERENCES playlists(id) ON DELETE CASCADE,
    media_file_id BIGINT NOT NULL
        REFERENCES media_files(id) ON DELETE CASCADE,
    position INTEGER NOT NULL CHECK (position >= 0),

    PRIMARY KEY (playlist_id, media_file_id),
    UNIQUE (playlist_id, position)
);

CREATE TABLE IF NOT EXISTS processing_tasks (
    id BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    description TEXT NOT NULL,
    status VARCHAR(20) NOT NULL DEFAULT 'Pending'
        CHECK (status IN ('Pending', 'Running', 'Completed', 'Failed')),
    created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

-- Indexes for frequently used queries.

CREATE INDEX IF NOT EXISTS idx_media_files_name
    ON media_files(name);

CREATE INDEX IF NOT EXISTS idx_processing_tasks_status
    ON processing_tasks(status);

CREATE INDEX IF NOT EXISTS idx_playlist_items_media
    ON playlist_items(media_file_id);
