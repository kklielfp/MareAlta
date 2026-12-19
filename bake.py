import bpy as b,os
from math import *
from mathutils import Vector
b.ops.wm.read_factory_settings(use_empty=True)
S=b.context.scene
def mat(n,c,m=0,r=.32):
 a=b.data.materials.new(n);a.use_nodes=True;p=a.node_tree.nodes['Principled BSDF'].inputs;p['Base Color'].default_value=(*c,1);p['Metallic'].default_value=m;p['Roughness'].default_value=r;return a
Y=mat('Canário',(1,.655,.001),.21,.21);K=mat('Borracha',(.008,.011,.016),0,.52);C=mat('Cromo',(.65,.72,.8),.86,.19);G=mat('Vidro',(.017,.043,.068),.46,.125);R=mat('Rubi',(.65,.009,.006),.28,.22);A=mat('Âmbar',(1,.164,.003));W=mat('Lente',(.86,.92,1),.31,.15);D=mat('Vincos',(.13,.065,.002))
def mesh(v,f,m,s=False):
 a=b.data.meshes.new(m.name);a.from_pydata(v,[],f);o=b.data.objects.new(m.name,a);S.collection.objects.link(o);a.materials.append(m)
 for p in a.polygons:p.use_smooth=s
 return o
def loft(L,m,s=False,cap=True):
 n=len(L[0]);l=n*(len(L)-1);f=[(i,i-j+(j+1)%n,i-j+(j+1)%n+n,i+n) for i in range(l) for j in [i%n]]
 if cap:f+=[tuple(reversed(range(n))),tuple(range(l,l+n))]
 return mesh(sum(L,[]),f,m,s)
def box(x,y,z,a,h,d,m,e=0):
 o=loft([[(x+i*a/2,y+j*h/2,z+k*d/2)for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]]for k in [-1,1]],m)
 if e:q=o.modifiers.new('Edge','BEVEL');q.width=e;q.segments=1;q.harden_normals=True
 return o
def rod(a,z,r,m,n=6):
 t=(Vector(z)-Vector(a)).normalized();u=t.orthogonal().normalized();v=t.cross(u)
 return loft([[Vector(p)+r*(u*cos(i*tau/n)+v*sin(i*tau/n)) for i in range(n)]for p in [a,z]],m,True)
def line(P,r,m):
 for a,z in zip(P,P[1:]):rod(a,z,r,m)
wheels=[-1.2,1.2]
X=[-1.945,-1.89,-1.75,0,.65,1.7,1.89,1.94]
for x in wheels:X += [x+.355*cos(i*pi/12) for i in range(13)]
def H(x):return .874+.018*x-.065*max(0,-x-.88)-.035*max(0,abs(x)-1.86)*10
def section(x):
 h=H(x);w=.8-.045*max(0,abs(x)-1.78)/.165;dx=min(abs(x-t) for t in wheels);z=.19 if dx>.356 else .294+sqrt(max(0,.355**2-dx**2))
 side=[(.49,z), (w-.03,z),(w,z+.034),(w+.008,z+.095),(w+.003,h-.079),(w-.005,h-.033),(w-.045,h-.006),(.57,h)]
 return [(x,i*y,t)for i in [1,-1]for y,t in (side if i==1 else side[::-1])]
loft([section(x) for x in sorted(X)],Y,True)
for x in wheels:
 for i in [-1,1]:
  line([(x+.356*cos(j*pi/12),i*.806,.313+.356*sin(j*pi/12))for j in range(13)],.012,Y)
# cabin
def cab(z,a,d,w):return [(x,y,z)for x,y in [(a,-w+.09),(a+.053,-w),(d-.062,-w),(d,-w+.09),(d,w-.09),(d-.062,w),(a+.053,w),(a,w-.09)]]
loft([cab(.835,-.911,1.875,.766),cab(1.375,-.476,1.568,.678)],Y)
loft([cab(1.361,-.496,1.592,.692),cab(1.394,-.483,1.58,.683),cab(1.429,-.38,1.475,.6),cab(1.447,-.19,1.31,.46)],Y,True)
for i in [-1,1]:
 def side(x,z):return (x,i*(.773-(z-.835)*.163),z)
 for pts in [[(-.797,.902),(-.53,1.29),(-.508,.902)],[(-.49,.902),(-.49,1.32),(-.453,1.338),(.396,1.338),(.424,.902)],[(.478,.902),(.449,1.338),(1.44,1.338),(1.49,1.302),(1.718,.953),(1.693,.902)]]:
  p=[side(x,z) for x,z in pts];mesh(p,[tuple(range(len(p)))],G);line(p+[p[0]],.009,K)
 line([side(-.48,1.37),side(1.54,1.37)],.009,C)
 line([(-.85,i*.809,.675),(-.822,i*.81,.275),(.435,i*.81,.275),(.435,i*.811,.839)],.004,D)
 rod((-1.8,i*.799,.828),(1.82,i*.8,.86),.008,C)
 box(.279,i*.823,.77,.155,.032,.026,C,.009)
 box(0,i*.8,.217,1.68,.03,.026,C)
 for j in range(12):box(1.13+.029*j,i*.808,.756,.015,.012,.105,D)
 rod((-.692,i*.759,.91),(-.675,i*.91,.989),.016,C)
 box(-.674,i*.934,1.005,.064,.15,.085,C,.023)
 rod((-1.93,i*.541,H(-1.93)+.006),(-.913,i*.567,H(-.913)+.006),.004,D)
 # wheels
 for x in wheels:
  def lathe(P,m,n=28):
   loft([[(x+r*cos(j*tau/n),i*y,.299+r*sin(j*tau/n))for j in range(n)]for y,r in P],m,True,False)
  lathe([(.609,.17),(.602,.26),(.623,.292),(.642,.3),(.738,.3),(.764,.29),(.787,.249),(.79,.187),(.776,.17)],K)
  lathe([(.774,.187),(.796,.188),(.796,.176),(.772,.156),(.786,.128),(.803,.117),(.806,.001)],C)
  for j in range(10):
   a=j*tau/10;u=x+.146*cos(a);v=.299+.146*sin(a);rod((u,i*.777,v),(u,i*.791,v),.019,K,8)
  rod((x,i*.8,.299),(x,i*.822,.299),.078,C,20)
  rod((x,i*.822,.299),(x,i*.827,.299),.047,K,16)
for a,d,z,i in [(-.876,-.531,.894,-1),(1.829,1.603,.934,1)]:
 p=[(a,-.65,z),(a,.65,z),(d,.577,1.329),(d,-.577,1.329)]
 mesh(p,[(0,1,2,3)],G);line(p+[p[0]],.014,K)
 for t in [-1,1]:
  box(i*1.948,t*.535,.35,.162,.546,.104,C,.023)
 box(i*1.993,0,.35,.095,1.59,.103,C,.022)
 box(i*2.042,0,.35,.013,1.56,.032,K)
 box((i*2.05 if i<0 else 1.969),0,(.339 if i<0 else .565),.018,.366,.115,W,.008)
 for j in range(7):box((i*2.061 if i<0 else 1.98),(j-3)*.04,(.337 if i<0 else .565),.006,.022,.058,K)
for i in [-1,1]:
 box(-1.95,i*.525,.558,.064,.424,.226,C,.032)
 for y in [i*.431,i*.613]:
  for x,r,m in [(-1.99,.09,K),(-2,.08,C),(-2.009,.067,W),(-2.012,.036,C)]:
   rod((x+.022,y,.557),(x,y,.557),r,m,20)
 box(-2.045,i*.628,.355,.018,.174,.068,A,.008)
 box(1.95,i*.54,.574,.058,.364,.16,K,.019)
 for j in range(2):
  box(1.985,i*.491,.537+j*.073,.027,.249,.064,R,.01)
  box(1.985,i*.665,.537+j*.073,.026,.082,.064,A,.009)
 rod((-.889,i*.31-.175,.918),(-.925,i*.31+.175,.918),.009,K)
rod((-1.99,0,.556),(-1.996,0,.556),.051,K,20)
for path in [[(-.023,.036),(0,-.002),(.023,.036)],[(-.042,.012),(-.021,-.034),(0,-.011),(.021,-.034),(.042,.012)]]:line([(-2,y,.556+z)for y,z in path],.006,C)
box(1.951,0,.749,.02,1.407,.026,C)
box(-1.955,0,.552,.025,.72,.016,C)
rod((-1.96,0,.556),(-1.99,0,.556),.062,C,20)
rod((1.76,-.5,.171),(2.021,-.5,.171),.031,K,12)
box(0,0,.224,3.7,1.25,.089,K)
# Convert the static shell to signed millimetres. Wheels are animated in game.
with open('casco.inc','w') as f:
 for o in S.objects:
  if o.type!='MESH':continue
  ctr=sum((v.co for v in o.data.vertices),Vector())/len(o.data.vertices)
  if abs(abs(ctr.x)-1.2)<.19 and ctr.z<.46 and abs(ctr.y)>.56:continue
  a=o.evaluated_get(b.context.evaluated_depsgraph_get()).data
  a.calc_loop_triangles()
  for t in a.loop_triangles:
   f.write('{'+','.join(str(round(k*1000))for j in t.vertices for p in [a.vertices[j].co] for k in (-p.x,p.z,p.y))+','+str([Y,K,C,G,R,A,W,D].index(o.active_material))+'},\n')
