"""Refactored version - two-function structure with context"""

def setup(args):
    """Main setup - now uses helper function"""
    return setup_helper(args)


def setup_helper(context):
    """Helper function with context handling"""

    # Parse arguments from context
    use_cache = context.get('use_cache', False)
    recording_mode = context.get('recording_mode', False)

    # Build configuration with context-aware logic
    config = {
        'host': 'localhost',
        'port': 8080,
        'timeout': 30,
        'live_mode': not recording_mode,
        'debug': True,
    }

    return start_server(config)


def start_server(config):
    print(f"Starting server with {config}")
    return True
