import sqlite3
from datetime import datetime
from config import Config

class SmartHomeDatabase:
    def __init__(self, db_path=None):
        self.db_path = db_path or Config.DATABASE_PATH
        self.init_databases()
    
    def init_databases(self):
        """Initialize database tables"""
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS command_log (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                timestamp TEXT NOT NULL,
                command TEXT NOT NULL,
                source TEXT NOT NULL,
                status TEXT DEFAULT 'sent'
            )
        ''')
        
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS sensor_log (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                sensor_name TEXT NOT NULL,
                event_type TEXT NOT NULL,
                timestamp TEXT NOT NULL,
                details TEXT
            )
        ''')
        
        conn.commit()
        conn.close()
        print("✓ Databases initialized successfully")
    
    def log_command(self, command, source='web'):
        timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
        with sqlite3.connect(self.db_path) as conn:
            cursor = conn.cursor()
            cursor.execute('''
                INSERT INTO command_log (timestamp, command, source)
                VALUES (?, ?, ?)
            ''', (timestamp, command, source))
            return cursor.lastrowid
    
    def log_sensor_event(self, sensor_name, event_type, details=None):
        timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
        with sqlite3.connect(self.db_path) as conn:
            cursor = conn.cursor()
            cursor.execute('''
                INSERT INTO sensor_log (sensor_name, event_type, timestamp, details)
                VALUES (?, ?, ?, ?)
            ''', (sensor_name, event_type, timestamp, details))
            return cursor.lastrowid
    
    def get_command_history(self, limit=100):
        with sqlite3.connect(self.db_path) as conn:
            cursor = conn.cursor()
            cursor.execute('''
                SELECT id, timestamp, command, source, status
                FROM command_log
                ORDER BY id DESC
                LIMIT ?
            ''', (limit,))
            columns = ['id', 'timestamp', 'command', 'source', 'status']
            return [dict(zip(columns, row)) for row in cursor.fetchall()]
    
    def get_sensor_history(self, limit=100):
        with sqlite3.connect(self.db_path) as conn:
            cursor = conn.cursor()
            cursor.execute('''
                SELECT id, sensor_name, event_type, timestamp, details
                FROM sensor_log
                ORDER BY id DESC
                LIMIT ?
            ''', (limit,))
            columns = ['id', 'sensor_name', 'event_type', 'timestamp', 'details']
            return [dict(zip(columns, row)) for row in cursor.fetchall()]
    
    def get_command_statistics(self):
        with sqlite3.connect(self.db_path) as conn:
            cursor = conn.cursor()
            cursor.execute('SELECT source, COUNT(*) as count FROM command_log GROUP BY source')
            return {source: count for source, count in cursor.fetchall()}
    
    def get_sensor_statistics(self):
        with sqlite3.connect(self.db_path) as conn:
            cursor = conn.cursor()
            cursor.execute('SELECT sensor_name, event_type, COUNT(*) as count FROM sensor_log GROUP BY sensor_name, event_type')
            results = cursor.fetchall()
            stats = {}
            for sensor, event, count in results:
                if sensor not in stats:
                    stats[sensor] = {}
                stats[sensor][event] = count
            return stats