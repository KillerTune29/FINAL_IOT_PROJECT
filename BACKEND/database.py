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
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
        cursor.execute('''
            INSERT INTO command_log (timestamp, command, source)
            VALUES (?, ?, ?)
        ''', (timestamp, command, source))
        command_id = cursor.lastrowid
        conn.commit()
        conn.close()
        return command_id
    
    def log_sensor_event(self, sensor_name, event_type, details=None):
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
        cursor.execute('''
            INSERT INTO sensor_log (sensor_name, event_type, timestamp, details)
            VALUES (?, ?, ?, ?)
        ''', (sensor_name, event_type, timestamp, details))
        event_id = cursor.lastrowid
        conn.commit()
        conn.close()
        return event_id
    
    def get_command_history(self, limit=100):
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        cursor.execute('''
            SELECT id, timestamp, command, source, status
            FROM command_log
            ORDER BY id DESC
            LIMIT ?
        ''', (limit,))
        columns = ['id', 'timestamp', 'command', 'source', 'status']
        results = [dict(zip(columns, row)) for row in cursor.fetchall()]
        conn.close()
        return results
    
    def get_sensor_history(self, limit=100):
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        cursor.execute('''
            SELECT id, sensor_name, event_type, timestamp, details
            FROM sensor_log
            ORDER BY id DESC
            LIMIT ?
        ''', (limit,))
        columns = ['id', 'sensor_name', 'event_type', 'timestamp', 'details']
        results = [dict(zip(columns, row)) for row in cursor.fetchall()]
        conn.close()
        return results
    
    def get_command_statistics(self):
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        cursor.execute('SELECT source, COUNT(*) as count FROM command_log GROUP BY source')
        results = cursor.fetchall()
        conn.close()
        return {source: count for source, count in results}
    
    def get_sensor_statistics(self):
        conn = sqlite3.connect(self.db_path)
        cursor = conn.cursor()
        cursor.execute('SELECT sensor_name, event_type, COUNT(*) as count FROM sensor_log GROUP BY sensor_name, event_type')
        results = cursor.fetchall()
        conn.close()
        stats = {}
        for sensor, event, count in results:
            if sensor not in stats:
                stats[sensor] = {}
            stats[sensor][event] = count
        return stats