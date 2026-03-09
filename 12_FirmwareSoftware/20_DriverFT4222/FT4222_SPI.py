import time
import ft4222
from ft4222.GPIO import Dir, Port, Output

# list devices
nbDev = ft4222.createDeviceInfoList()
for i in range(nbDev):
    print(ft4222.getDeviceInfoDetail(i, False))

# open device with default description 'FT4222 B'
dev = ft4222.openByDescription('FT4222 B')

# use GPIO2 as gpio (not suspend out)
dev.setSuspendOut(False)
# use GPIO3 as gpio (not wakeup)
dev.setWakeUpInterrupt(False)

# init GPIO2 as output
dev.gpio_Init(gpio2 = Dir.OUTPUT)
# generate a square wave signal with GPIO2
while True:
    dev.gpio_Write(Port.P2, Output.HIGH)
    time.sleep(0.1)
    dev.gpio_Write(Port.P2, Output.LOW)
    time.sleep(0.1)