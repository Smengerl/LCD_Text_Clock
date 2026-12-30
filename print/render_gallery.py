"""Renders the pictures in print/gallery with Fusion's local renderer.

Runs inside Fusion with LCD open, read-only and unchanged. It stands the clock up and moves parts for the exploded view: close the design without saving afterwards."""
import os, math, time
import adsk.core, adsk.fusion

REPO = '~/Coding/LCD_Text_Clock'  # where this repository is checked out
SIZE, QUALITY = (1600, 1200), 75
BUTTONS = ['Upper_part', 'Lower_part', 'Pushbutton_base', 'Pushbutton_cover', '_Button PCB']
PLAIN = ['Upper_part_nobuttons', 'Lower_part_nobuttons']
S = 'Innensechskantschraube DIN EN ISO 4762 - M3 x %d Stahl 4.6 Einfach'
INNER = ['_Display', '_ESP', S % 5, S % 8, S % 10]
# az/el: camera direction in degrees (az 0 = front), width: visible width in cm,
# explode: offset in cm along the model axes (z = out of the front, y = up)
SHOTS = [
    {'name': 'hero', 'az': -28, 'el': 16, 'width': 18, 'show': BUTTONS + INNER},
    {'name': 'plain', 'az': 30, 'el': 18, 'width': 18, 'show': PLAIN + INNER},
    {'name': 'back', 'az': 150, 'el': 24, 'width': 18, 'show': BUTTONS + INNER},
    {'name': 'inside', 'az': -24, 'el': 28, 'width': 18, 'show': BUTTONS[1:] + ['_ESP', S % 5]},
    {'name': 'exploded', 'az': -68, 'el': 20, 'width': 33, 'ground': False, 'show': BUTTONS + INNER + ['_Acrylic'],
     'explode': {S % 10: (0, 0, -5.5), 'Lower_part': (0, 0, -2.5), S % 5: (0, 0, 1.5), S % 8: (0, 0, 2.8),
                 '_Display': (0, 0, 5.5), '_Acrylic': (0, 0, 8.5), 'Upper_part': (0, 0, 12),
                 'Pushbutton_base': (0, 2.2, -2.5), 'Pushbutton_cover': (0, 3.6, -2.5), '_Button PCB': (0, 2.9, -2.5)}},
]


def run(_context: str):
    app = adsk.core.Application.get()
    d = app.activeDocument
    assert d.name.split(' v')[0] == 'LCD' and d.dataFile.isReadOnly and not d.isModified
    des = adsk.fusion.Design.cast(d.products.itemByProductType('DesignProductType'))
    out = os.path.join(os.path.expanduser(REPO), 'print', 'gallery')
    occs = list(des.rootComponent.allOccurrences)
    home = [o.transform2 for o in occs]
    s = des.renderManager.sceneSettings
    s.backgroundSolidColor = adsk.core.Color.create(34, 40, 54, 255)
    s.isGroundReflections = False
    r = des.renderManager.rendering
    r.aspectRatio = adsk.fusion.RenderAspectRatios.CustomRenderAspectRatio
    r.resolutionWidth, r.resolutionHeight = SIZE
    r.renderQuality = QUALITY
    r.isBackgroundTransparent = False
    vp = app.activeViewport
    stand = adsk.core.Matrix3D.create()
    stand.setToRotation(math.pi / 2, adsk.core.Vector3D.create(1, 0, 0), adsk.core.Point3D.create(0, 0, 0))

    for shot in SHOTS:
        for o, m in zip(occs, home):
            o.isLightBulbOn = o.component.name in shot['show']
            m = m.copy()
            move = shot.get('explode', {}).get(o.component.name)
            if move:
                t = m.translation
                m.translation = adsk.core.Vector3D.create(t.x + move[0], t.y + move[1], t.z + move[2])
            m.transformBy(stand)
            o.transform2 = m
        adsk.doEvents()
        s.isGroundDisplayed = shot.get('ground', True)
        boxes = [b.boundingBox for o in occs if o.isVisible for b in o.bRepBodies if b.isVisible]
        t = adsk.core.Point3D.create(*[(min(getattr(x.minPoint, k) for x in boxes)
                                        + max(getattr(x.maxPoint, k) for x in boxes)) / 2 for k in 'xyz'])
        a, e = math.radians(shot['az']), math.radians(shot['el'])
        direction = adsk.core.Vector3D.create(math.sin(a) * math.cos(e), -math.cos(a) * math.cos(e), math.sin(e))
        angle = 0.3
        direction.scaleBy(shot['width'] * min(vp.width, vp.height) / vp.width / 2 / math.tan(angle / 2))
        eye = t.copy()
        eye.translateBy(direction)
        c = adsk.core.Camera.create()
        c.cameraType = adsk.core.CameraTypes.PerspectiveCameraType
        c.target, c.eye = t, eye
        c.upVector = adsk.core.Vector3D.create(0, 0, 1)
        c.perspectiveAngle = angle
        fu = r.startLocalRender(os.path.join(out, shot['name'] + '.jpg'), c)
        while fu.renderState in (adsk.fusion.LocalRenderStates.QueuedLocalRenderState,
                                 adsk.fusion.LocalRenderStates.ProcessingLocalRenderState):
            adsk.doEvents()
            time.sleep(0.2)
        print(shot['name'], fu.renderState, flush=True)
