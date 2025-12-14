# BACKEND/flask_server.py - Mobile-Ready Version

from flask import Flask, send_from_directory
from flask_cors import CORS
from config import Config
from database import SmartHomeDatabase
from routes import setup_routes
import os
import socket

app = Flask(__name__)

# Configure CORS to allow mobile devices with comprehensive settings
CORS(app, 
     resources={
         r"/*": {
             "origins": "*",
             "methods": ["GET", "POST", "OPTIONS", "HEAD"],
             "allow_headers": ["Content-Type", "Accept", "Authorization"],
             "expose_headers": ["Content-Type"],
             "supports_credentials": False,
             "max_age": 3600
         }
     },
     send_wildcard=True,
     always_send=True)

# Disable auto-reload
app.config['TEMPLATES_AUTO_RELOAD'] = False

# Initialize database
db = SmartHomeDatabase()

# Setup API routes
setup_routes(app, db)

# Serve static files from WEBSITE directory
WEBSITE_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'WEBSITE')

@app.route('/')
def serve_index():
    """Serve the main HTML file"""
    response = send_from_directory(WEBSITE_DIR, 'index.html')
    # Add CORS headers
    response.headers['Access-Control-Allow-Origin'] = '*'
    response.headers['Cache-Control'] = 'no-cache, no-store, must-revalidate'
    return response

@app.route('/<path:path>')
def serve_static(path):
    """Serve other static files"""
    try:
        response = send_from_directory(WEBSITE_DIR, path)
        response.headers['Access-Control-Allow-Origin'] = '*'
        return response
    except:
        return send_from_directory(WEBSITE_DIR, 'index.html')

# Add OPTIONS handler for CORS preflight
@app.route('/api/<path:path>', methods=['OPTIONS'])
def handle_options(path):
    """Handle CORS preflight requests"""
    response = app.make_response('')
    response.headers['Access-Control-Allow-Origin'] = '*'
    response.headers['Access-Control-Allow-Methods'] = 'GET, POST, OPTIONS'
    response.headers['Access-Control-Allow-Headers'] = 'Content-Type, Accept'
    return response

def get_local_ip():
    """Get the local IP address of this machine"""
    try:
        # Create a socket connection to determine the local IP
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.connect(("8.8.8.8", 80))
        local_ip = s.getsockname()[0]
        s.close()
        return local_ip
    except:
        return "localhost"

if __name__ == '__main__':
    local_ip = get_local_ip()
    
    print("\n" + "="*60)
    print("🚀 SMART HOME SYSTEM STARTED")
    print("="*60)
    print(f"📊 Database: Initialized")
    print(f"📁 Serving from: {WEBSITE_DIR}")
    print("\n" + "="*60)
    print("🌐 ACCESS URLs:")
    print("="*60)
    print(f"📱 From this computer:")
    print(f"   → http://localhost:{Config.PORT}")
    print(f"   → http://127.0.0.1:{Config.PORT}")
    print(f"\n📱 From mobile/other devices on same network:")
    print(f"   → http://{local_ip}:{Config.PORT}")
    print("\n" + "="*60)
    print("📡 API Endpoints:")
    print("="*60)
    print(f"   POST http://{local_ip}:{Config.PORT}/api/command")
    print(f"   POST http://{local_ip}:{Config.PORT}/api/sensor")
    print(f"   GET  http://{local_ip}:{Config.PORT}/api/commands")
    print(f"   GET  http://{local_ip}:{Config.PORT}/api/sensors")
    print(f"   GET  http://{local_ip}:{Config.PORT}/api/statistics")
    print("\n" + "="*60)
    print("💡 TIPS:")
    print("="*60)
    print("   • Make sure devices are on the same Wi-Fi network")
    print("   • Check firewall settings if mobile can't connect")
    print("   • Voice recognition works on mobile browsers!")
    print("="*60 + "\n")
    
    # Run server
    app.run(
        debug=True,
        host=Config.HOST,
        port=Config.PORT,
        use_reloader=False,
        threaded=True
    )