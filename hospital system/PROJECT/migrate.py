from main import db, app

def upgrade():
    with app.app_context():
        # Add the image column if it doesn't exist
        try:
            db.engine.execute("ALTER TABLE patients ADD COLUMN image VARCHAR(200)")
            print("Successfully added image column to patients table")
        except Exception as e:
            if "Duplicate column name" in str(e):
                print("Image column already exists")
            else:
                print(f"Error: {str(e)}")

if __name__ == "__main__":
    upgrade() 