"""Base version - simple single function"""

def setup():
    """Simple setup function"""

    config = {
        'host': 'localhost',
        'port': 8080,
        'timeout': 30,
        'ssl_enabled': True,
    }

    return start_server(config)


def start_server(config):
    print(f"Starting server with {config}")
    return True
