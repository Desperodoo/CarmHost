import time
import server
import logging
from basic.detect import model

@server.app.route('/api/perception/origin', methods=['GET'])
def getOriginalImg():
   try:
      start_time = time.time()
      img = model.get_rgb('binary')
      print("get_rgb Time elapsed: ", time.time() - start_time)
      return server.response(img)
   
   except Exception as e:
      logging.exception(e)
      return server.failed()

@server.app.route('/api/perception/identify', methods=['GET'])
def getIdentifyImg():
   try:
      base = server.request.args.get('base', 'color')
      start_time = time.time()

      if base == 'color':
         img = model.detect_color(True)
      else:
         img, obj, pos = model.detect_shape(True)
         print(obj)
         print(pos)
      print("detect '", base, "\b', Time elapsed: ", time.time() - start_time)

      return server.response(img)
   except Exception as e:
      logging.exception(e)
      return server.failed()


@server.app.route('/api/perception/pose', methods=['GET'])
def getOriginalPose():
   try:
      base = server.request.args.get('base', '')

      start_time = time.time()

      # if base == 'color':
      #    color = server.request.args.get('color', '')
      #    print('base = color, color =', color)
      if base == 'shape':
         shape = server.request.args.get('shape', '')
         print('base = shape, shape =', shape)
         img, obj, pos = model.detect_shape(True, shape)
         print("detect '", base, "\b', get obj pos, Time elapsed: ", time.time() - start_time)
         pose = []
         for i, p in enumerate(pos):
            pose.append(float(format(p, '.4f')))
         print(pos)
         pose[2] = pose[2] + 0.1
         return server.successed(body={'data':pose})
         # todo
      elif base == 'any':
         print('base = any')
         img, obj, pos = model.detect_shape(True)
         print("detect '", base, "\b', get obj pos, Time elapsed: ", time.time() - start_time)
         for i, p in enumerate(pos):
            pos[i] = float(format(p, '.4f'))
         pos += orientation
         print(pos)
         return server.successed(body={'data':pos})

      return server.failed('unkown base: ' + base)
   except Exception as e:
      logging.exception(e)
      return server.failed()
