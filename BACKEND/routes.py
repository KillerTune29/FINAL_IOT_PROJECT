from flask import request, jsonify
from datetime import datetime

def setup_routes(app, db):
    @app.route('/')
    def index():
        return jsonify({
            'message': 'Smart Home API Server',
            'version': '1.0',
            'endpoints': {
                'POST /api/command': 'Log a command',
                'POST /api/sensor': 'Log a sensor event',
                'GET /api/commands': 'Get command history',
                'GET /api/sensors': 'Get sensor history',
                'GET /api/statistics': 'Get statistics'
            }
        })

    @app.route('/api/command', methods=['POST'])
    def log_command():
        try:
            data = request.get_json()
            command = data.get('command')
            source = data.get('source', 'web')
            
            if not command:
                return jsonify({'error': 'Command is required'}), 400
            
            command_id = db.log_command(command, source)
            
            return jsonify({
                'success': True,
                'command_id': command_id,
                'timestamp': datetime.now().strftime('%Y-%m-%d %H:%M:%S')
            }), 201
        
        except Exception as e:
            return jsonify({'error': str(e)}), 500

    @app.route('/api/sensor', methods=['POST'])
    def log_sensor():
        try:
            data = request.get_json()
            sensor_name = data.get('sensor_name')
            event_type = data.get('event_type')
            details = data.get('details')
            
            if not sensor_name or not event_type:
                return jsonify({'error': 'sensor_name and event_type are required'}), 400
            
            event_id = db.log_sensor_event(sensor_name, event_type, details)
            
            return jsonify({
                'success': True,
                'event_id': event_id,
                'timestamp': datetime.now().strftime('%Y-%m-%d %H:%M:%S')
            }), 201
        
        except Exception as e:
            return jsonify({'error': str(e)}), 500

    @app.route('/api/commands', methods=['GET'])
    def get_commands():
        try:
            limit = request.args.get('limit', 100, type=int)
            commands = db.get_command_history(limit)
            return jsonify({
                'success': True,
                'count': len(commands),
                'commands': commands
            })
        
        except Exception as e:
            return jsonify({'error': str(e)}), 500

    @app.route('/api/sensors', methods=['GET'])
    def get_sensors():
        try:
            limit = request.args.get('limit', 100, type=int)
            sensors = db.get_sensor_history(limit)
            return jsonify({
                'success': True,
                'count': len(sensors),
                'sensors': sensors
            })
        
        except Exception as e:
            return jsonify({'error': str(e)}), 500

    @app.route('/api/statistics', methods=['GET'])
    def get_statistics():
        try:
            cmd_stats = db.get_command_statistics()
            sensor_stats = db.get_sensor_statistics()
            
            return jsonify({
                'success': True,
                'command_statistics': cmd_stats,
                'sensor_statistics': sensor_stats
            })
        
        except Exception as e:
            return jsonify({'error': str(e)}), 500