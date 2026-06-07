
CREATE TABLE IF NOT EXISTS users(
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    cc_hash VARCHAR(64) NOT NULL
);

CREATE TABLE IF NOT EXISTS bookmarks (
    id SERIAL PRIMARY KEY,
    user_id UUID REFERENCES users(id),
    encrypted_bookmark TEXT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- for secure gen_random_uuid
CREATE EXTENSION IF NOT EXISTS pgcrypto;

-- Create indexes for faster lookups
CREATE INDEX IF NOT EXISTS idx_users_cc_hash  ON users(cc_hash);
CREATE INDEX IF NOT EXISTS idx_bookmarks_user ON bookmarks(user_id);

-- Grant permissions 
GRANT ALL PRIVILEGES ON DATABASE bookmarks TO postgres;
GRANT ALL PRIVILEGES ON ALL TABLES IN SCHEMA public TO postgres;
GRANT ALL PRIVILEGES ON ALL SEQUENCES IN SCHEMA public TO postgres;
