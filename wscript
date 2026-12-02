# Build the watch C binary for each declared platform, then bundle PebbleKit JS.
top = '.'
out = 'build'


def options(ctx):
    ctx.load('pebble_sdk')


def configure(ctx):
    ctx.load('pebble_sdk')


def build(ctx):
    ctx.load('pebble_sdk')
    binaries = []

    for platform in ctx.env.TARGET_PLATFORMS:
        ctx.set_env(ctx.all_envs[platform])
        ctx.set_group(ctx.env.PLATFORM_NAME)
        elf = '{}/pebble-app.elf'.format(ctx.env.BUILD_DIR)
        # Waf appends generated source nodes; start with a fresh list per platform.
        ctx.pbl_program(source=ctx.path.ant_glob('src/**/*.c'), target=elf)
        binaries.append({'platform': platform, 'app_elf': elf})

    ctx.set_group('bundle')
    ctx.pbl_bundle(
        binaries=binaries,
        js=ctx.path.ant_glob('src/pkjs/**/*.js'),
        js_entry_file='src/pkjs/index.js',
    )
