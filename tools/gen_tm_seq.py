# Emit the on() body for the TM NT35510S panel from the stock PD1309F_EX dtb dts.
import re,sys
d=open(sys.argv[1]).read()
i=d.index('qcom,mdss_dsi_nt35510s_fwvga_cmd_tm {'); j=d.index('\n\t\t\t};',i); blk=d[i:j]
m=re.search(r'qcom,mdss-dsi-on-command = ([^;]*);',blk).group(1)
if m.strip().startswith('['): b=bytes.fromhex(re.search(r'\[([^\]]*)\]',m).group(1).replace(' ',''))
else: b=b''.join(int(x,16).to_bytes(4,'big') for x in re.findall(r'0x[0-9a-fA-F]+',m))
out=[];p=0
while p+7<=len(b):
    dt,last,vc,ack,wait,_,ln=b[p:p+7]; pl=b[p+7:p+7+ln]; p+=7+ln
    if dt in (0x29,0x23,0x13):
        args=', '.join('0x%02x'%x for x in pl)
        out.append('\tmipi_dsi_generic_write_seq_multi(&dsi_ctx, %s);'%args)
    elif dt in (0x39,0x15):
        out.append('\tmipi_dsi_dcs_write_seq_multi(&dsi_ctx, %s);'%', '.join('0x%02x'%x for x in pl))
    elif dt==0x05 and pl[0]==0x11: out.append('\tmipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);')
    elif dt==0x05 and pl[0]==0x29: out.append('\tmipi_dsi_dcs_set_display_on_multi(&dsi_ctx);')
    else: raise SystemExit('unhandled dtype %x %s'%(dt,pl.hex()))
    if wait: out.append('\tmipi_dsi_msleep(&dsi_ctx, %d);'%wait)
assert p==len(b),(p,len(b))
print('\n'.join(out))
