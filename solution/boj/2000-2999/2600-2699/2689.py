# BOJ 2689 - I²C
# 난이도: Gold I
# 푼 날짜: 2026-11-24
# https://www.acmicpc.net/problem/2689

tc = int(input())
BIT_PER_LINE = 40

IDLE = 0
TELL_ADDR = 1
TELL_RW = 2
SLAVE_WAITING = 3
TRANSFER_DATA = 4
MASTER_WAITING = 5
DATA_ACK_WAITING = 6
TERMINATED = 7

DEBUG = False


def debug_print(*args, **kwargs):
    if DEBUG:
        print(*args, **kwargs)


for t in range(tc):
    debug_print("TC", t)
    
    bit_count = int(input())
    bits = ""
    
    for c in range((bit_count - 1) // BIT_PER_LINE + 1):
        bits = bits + input()
        
    mode = IDLE
    prev_state = None
    address = 0
    addr_count = 0
    is_read = None
    data_bits = 0
        
    for i in range(bit_count):
        scl = bits[i * 2]
        sda = bits[i * 2 + 1]
        
        debug_print(scl, sda)
        
        state = bits[i * 2 : (i * 2 + 2)]
        
        if mode == IDLE:
            # Start bit
            if prev_state == "11" and state == "10":
                debug_print("START BIT")
                mode = TELL_ADDR
        elif mode == TELL_ADDR:
            if prev_state[0] == '1' and scl == '0':
                address = address * 2 + (1 if sda == '1' else 0)
                addr_count += 1
            elif addr_count == 7:
                mode = TELL_RW
                debug_print(f"ADDRESS = {hex(address)}, NOW TELL RW")
        elif mode == TELL_RW:
            if prev_state[0] == '1' and scl == '0':
                is_read = sda == '1'
            else:
                mode = SLAVE_WAITING
                debug_print(f"IS_READ = {is_read}, NOW WAITING FOR SLAVE ACK")
        elif mode == SLAVE_WAITING:
            if prev_state[0] == '0' and state == '10':
                debug_print(f"SLAVE ACK CONFIRMED, NOW TRANSFER DATA")
                mode = TRANSFER_DATA
            elif prev_state[0] == '0' and state == '11':
                print(f"ERROR NO ACK FROM SLAVE {address:02X}")
                break
        elif mode == TRANSFER_DATA:
            if prev_state[0] == '0' and scl == '0':
                debug_print("SLEEPING..")
                mode = MASTER_WAITING
            elif prev_state == '10' and state == '11':
                debug_print(f"STOP BIT, RECEIVED TOTAL {data_bits} BITS")
                mode = TERMINATED
            elif prev_state[0] == '0' and scl == '1':
                debug_print(f"RECEIVED BIT {data_bits}")
                data_bits += 1
                
                if data_bits % 8 == 0:
                    debug_print("WAITING FOR DATA ACK")
                    mode = DATA_ACK_WAITING
        elif mode == MASTER_WAITING:
            if prev_state[0] == '0' and state == '10':
                debug_print("SLEEP FINISHED")
                mode = TRANSFER_DATA
        elif mode == DATA_ACK_WAITING:
            if prev_state[0] == '0' and state == '10':
                debug_print("DATA ACK CONFIRMED")
                mode = TRANSFER_DATA
            elif prev_state[0] == '0' and state == '11':
                print("ERROR NO ACK FOR DATA")
                break
        
        prev_state = state
        
    # End of the loop.
    if mode == IDLE:
        print("ERROR NO START BIT")
    elif mode == TRANSFER_DATA:
        print("ERROR NO STOP BIT")
    elif mode == TERMINATED:
        if is_read:
            print(f"READ OF {data_bits // 8} BYTES FROM SLAVE {address:02X}")
        else:
            print(f"WRITE OF {data_bits // 8} BYTES TO SLAVE {address:02X}")
    elif mode == DATA_ACK_WAITING:
        print("ERROR NO ACK FOR DATA")
