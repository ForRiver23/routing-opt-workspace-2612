"""Submit one isolated batch with an explicit wall-clock check at each step."""
import argparse,datetime
from link import HOME,main as remote,sync
def main():
    p=argparse.ArgumentParser()
    p.add_argument("label")
    p.add_argument("panel")
    p.add_argument("order",type=int)
    p.add_argument("names",nargs="+")
    p.add_argument("--mode",choices=("match","rate","score","telemetry","audit"),default="score")
    p.add_argument("--extra",nargs="*",default=[])
    p.add_argument("--new",type=int)
    p.add_argument("--qty",type=int,default=2)
    p.add_argument("--repeat",type=int,default=1)
    a=p.parse_args()
    assert not (HOME/"results"/(a.label+".json")).exists()
    assert datetime.datetime.now(datetime.timezone.utc)<datetime.datetime(2026,12,22,5,43,tzinfo=datetime.timezone.utc)
    build=[k for k in a.names if not (HOME/"results"/("cc_"+k+".json")).exists()]
    if build:
        sync(*[HOME/"src"/(k+".cpp") for k in build if k not in ("v15","v15raw","raw","frozen","san","sanraw","fpack","fraw")])
        remote(["build",*build])
    if a.new:
        remote(["gen",a.panel,str(a.new),str(a.qty)])
    remote(["run",a.label,a.panel,str(a.order),str(a.repeat),*a.names])
    if a.mode in ("telemetry","audit"):
        import signals
        getattr(signals,a.mode)(a.label)
    else:
        from analyze import analyze
        analyze(a.label,a.mode,*a.extra)
if __name__=="__main__":main()
