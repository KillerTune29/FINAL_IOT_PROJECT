from flask import Flask
from flask_cors import CORS
from config import Config
from database import SmartHomeDatabase
from routes import setup_routes

app = Flask(__name__)
CORS(app)

# Initialize database
db = SmartHomeDatabase()

# Setup routes
setup_routes(app, db)

if __name__ == '__main__':
    print("🚀 Smart Home API Server starting...")
    print("📊 Database initialized")
    print(f"🌐 Server running on http://{Config.HOST}:{Config.PORT}")
    print("\nAvailable endpoints:")
    print("  POST /api/command    - Log a command")
    print("  POST /api/sensor     - Log a sensor event")
    print("  GET  /api/commands   - Get command history")
    print("  GET  /api/sensors    - Get sensor history")
    print("  GET  /api/statistics - Get statistics")
    
    app.run(debug=Config.DEBUG, host=Config.HOST, port=Config.PORT)