# Platform IPC setup

### 1. Standard Platform IPC

It is enabled by default. Standard communication with VIP using dedicated IPC libraries.

Enable in `vehicle_m/apps/usrcmm/Android.bp`
by uncommenting proper commvip_if implementation file

```
"platform_ipc/commvip_if.cpp"
//"platform_ipc/ipc_simulator/commvip_if.cpp"
```

### 2. IPC simulator

IPC Simulator should be used only for testing purposes. Instead of connecting with VIP it will start simple UDP server and start waitng for connection from `ipc-simulator` cli tool.

### Example usage of cli tool

1. standard IPC message

example (VIP startup notif response)

```.sh
ipc-simulator --category 0x00 --opcode 0x14 --data 1,1,1,1,1,1,1,1,1,1,1
```


2. CAN IPC message (cat + opc + CAN frame id masking - handle internally)

example (enable reverse gear message)

```.sh
ipc-simulator --can-frame 0x9F --data 0x02
```

3. Listening (watching) messages sent from GVM

Simulator uses UDP socket, so to be able to listen for GVM messages you need to first send any message to register and be visible for usrcmmd server. Just add `--listen` at the end of the command.

> **NOTE:** IPC server logic is simple it will send GVM messages only to last connected client (improvement needed)

```.sh
ipc-simulator --can-frame 0x9F --data 0x02 --listen
```

Enable in `vehicle_m/apps/usrcmm/Android.bp`
by uncommenting proper commvip_if implementation file

```
//"platform_ipc/commvip_if.cpp"
"platform_ipc/ipc_simulator/commvip_if.cpp"
```

> **NOTE:** Remember to add `ipc-simulator` cli to `device.mk` to compile the tool and install it on the target
