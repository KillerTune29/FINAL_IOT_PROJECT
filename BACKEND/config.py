import os

class Config:
    # Database configuration
    DATABASE_PATH = 'smart_home.db'
    
    # Flask configuration
    DEBUG = True
    HOST = '0.0.0.0'
    PORT = 5000
    
    # CORS configuration
    CORS_ORIGINS = '*'
    
    # API configuration
    DEFAULT_LIMIT = 100
    MAX_LIMIT = 1000