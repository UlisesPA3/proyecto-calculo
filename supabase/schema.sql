-- Supabase SQL Schema for tracking calculations with Row Level Security (RLS)

-- 1. Create the calculations table
CREATE TABLE calculations (
    id UUID DEFAULT gen_random_uuid() PRIMARY KEY,
    user_id UUID REFERENCES auth.users(id) ON DELETE CASCADE,
    operation_type VARCHAR(50) NOT NULL, -- e.g., 'area', 'partial_fractions'
    expression_data JSONB NOT NULL,
    result TEXT,
    created_at TIMESTAMP WITH TIME ZONE DEFAULT NOW()
);

-- 2. Enable RLS on calculations table
ALTER TABLE calculations ENABLE ROW LEVEL SECURITY;

-- 3. Create policies
-- Users can read only their own calculations
CREATE POLICY "Users can read their own calculations"
ON calculations FOR SELECT
USING (auth.uid() = user_id);

-- Users can insert their own calculations
CREATE POLICY "Users can insert their own calculations"
ON calculations FOR INSERT
WITH CHECK (auth.uid() = user_id);

-- Users can delete their own calculations
CREATE POLICY "Users can delete their own calculations"
ON calculations FOR DELETE
USING (auth.uid() = user_id);
