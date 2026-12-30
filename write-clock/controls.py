"""Negative controls on the postprocessor, independent of the pinned digests."""
import driver,ledger

class Change:
    def __init__(self,p,body):
        self.stem,self.body=p.stem,body
    def read_text(self):
        return self.body

def reject(f,*args):
    try:
        f(*args)
    except AssertionError:
        return
    raise ValueError('accepted corruption')

def run(data,read):
    path=data/'80_950.txt'
    ledger.one(path,read)
    def replace(tag,j,val):
        body=path.read_text().splitlines()
        i=next(i for i,s in enumerate(body) if s.split()[0]==tag)
        row=body[i].split()
        row[j]=str(val)
        body[i]=' '.join(row)
        return Change(path,'\n'.join(body))
    reject(ledger.one,replace('step',8,0),read)
    reject(ledger.one,replace('primary',1,-100000000),read)
    reject(ledger.one,replace('initial',2,100000000),read)
    reject(ledger.one,replace('still',3,-300),read)
    reject(ledger.one,replace('step',7,100),read)
    d=driver.caps(driver.inputs((data/'80_1040.ports')))
    driver.short(d)
    reject(driver.short,dict(d,top=d['top']+2000))
    reject(driver.verify,dict(driver.limits,rest=2500))
    print('PASS seven corrupted inequalities and handoffs rejected')
