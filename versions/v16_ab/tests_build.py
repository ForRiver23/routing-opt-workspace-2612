from compose import *
from safety import *
from frontier_oracle import tiny_driver
from archive_oracle import driver
def code(n):return Path('variants',n+'.cpp').read_text('ascii')
def builds():
    step=fixed(7500000)
    jobs=[]
    for n in ARMS:
        s=code(n);p=code(n+'_submit')
        jobs.extend([(n+'_san',p,'clang',step+SAN),
                     (n+'_cut',expired(s,True),'gcc14'),
                     (n+'_fixed_r',s,'gcc14',step),
                     (n+'_fixed_p',p,'gcc14',step),
                     (n+'_fixed_crlf',p.replace('\n','\r\n'),'gcc14',step)])
    jobs.extend([('sanFrontier',tiny_driver(code('ab_fast_exact')),'clang',SAN),
                 ('sanMix',driver(code('ab_fast_exact')),'clang',SAN)])
    build_many(jobs,workers=6)
if __name__=='__main__':builds()
