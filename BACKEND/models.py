from datetime import datetime

class Command:
    def __init__(self, command, source='web', status='sent'):
        self.command = command
        self.source = source
        self.status = status
        self.timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
    
    def to_dict(self):
        return {
            'command': self.command,
            'source': self.source,
            'status': self.status,
            'timestamp': self.timestamp
        }

class SensorEvent:
    def __init__(self, sensor_name, event_type, details=None):
        self.sensor_name = sensor_name
        self.event_type = event_type
        self.details = details
        self.timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
    
    def to_dict(self):
        return {
            'sensor_name': self.sensor_name,
            'event_type': self.event_type,
            'details': self.details,
            'timestamp': self.timestamp
        }