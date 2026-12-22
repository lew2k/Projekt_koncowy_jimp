"""Public WordLab tests, Python 3.9+."""
import subprocess,sys
from pathlib import Path
from collections import defaultdict

root=Path(__file__).resolve().parent
exe=Path(sys.argv[1] if len(sys.argv)>1 else 'wordlab').resolve()
folders=[root/'przyklady',root/'eksperyment'] if len(sys.argv)<3 else [Path(sys.argv[2]).resolve()]
total=errors=0

def test(mode,board,args,allowed):
    global total,errors
    total+=1
    try:
        p=subprocess.run([exe,mode,base/'dictionary.txt',base/board,*args],
                         capture_output=True,text=True,encoding='utf-8',timeout=30)
        value=p.stdout
        if p.returncode==0 and value.endswith('\n') and value[:-1] in allowed:
            return
        print('BŁĄD',mode,board,*args,'kod',p.returncode,'wynik',repr(value[:350]),p.stderr[:120])
        print('Dopuszczalne:',str(sorted(v+'\n' for v in allowed))[:350])
    except (OSError,UnicodeError,subprocess.TimeoutExpired) as e:
        print('BŁĄD',mode,board,e)
    errors+=1

for base in folders:
    start=total
    read=lambda file:(base/file).read_text(encoding='utf-8').splitlines()
    if (base/'check.tsv').exists():
        for row in read('check.tsv')[1:]:
            name,move,want=row.split('\t')
            test('check',name,move.split(),{want})
    allowed=defaultdict(set)
    for row in read('optima.tsv'):
        name,answer=row.split('\t')
        allowed[name].add(answer)
    for name,want in allowed.items():
        test('solve',name,[],want)
        stem=Path(name).stem
        ans=base/('answers.txt' if stem=='A' else stem+'.answers.txt')
        if ans.exists() or (base/(stem+'.expected.txt')).exists():
            body='\n'.join(read(stem+'.expected.txt'))
            test('evaluate',name,[ans],{'BEST '+m+'\n'+body for m in want})
    print(base.name,total-start,'testów')
print(f'Zaliczone {total-errors}/{total}.')
sys.exit(int(errors!=0))
