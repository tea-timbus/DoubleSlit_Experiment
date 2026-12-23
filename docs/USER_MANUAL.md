# User manual

This manual shows, step by step, how to use the Double-Slit Experiment app.
To install and start it, follow the [README](../README.md) first.

## 1. The window

Start the app. After a few seconds you see this:

![The app just after it starts](images/start.png)

- **Left:** the settings of the experiment, and the controls for the particles.
- **Right:** what lands on the screen behind the slits.
    - The **yellow curve** shows how bright the wave is at each place on the screen.
    - The **band** below it is the screen itself. Every **white dot** is one particle that landed.
    - The numbers under the band show how far the screen reaches on each side of its middle.
    - **Particles** counts how many have landed so far.
- **Top right:** **Help**, and the switch between the **Screen** and **Tank 3D** views.

The app starts with light of wavelength 532 nm (like a green laser pointer) going through two slits that are 50 um wide
and 250 um apart, with the screen 1 m away. (um means micrometre, a thousandth of a millimetre.)

To close the app, click the red button of the window or press **Esc**.

## 2. Watch the pattern build up

The particles arrive one by one, at random places.

1. Move **Speed** all the way to the left (1 particle per frame).
2. Press **Restart** to clear the screen, wait two or three seconds, then press **Pause**.

![About 140 particles: the dots look almost random](images/few-particles.png)

With only a few dots, it is hard to see any pattern. But the dots never land where the
yellow curve is at zero.

3. Press **Resume** and move **Speed** all the way to the right (1000 particles per frame).

![Tens of thousands of particles: the stripes are clear](images/many-particles.png)

Now the stripes appear, exactly where the curve is high. Each particle lands in one spot, but
together they draw the pattern of a wave. This is **wave-particle duality**.

The screen keeps at most 100 000 particles. Then it says *"the screen is full: press restart"*.

| Control | What it does |
|---|---|
| **Pause / Resume** | stops and starts the particles |
| **Restart** | removes all the dots and starts again |
| **Speed** | how many particles arrive in each frame, from 1 to 1000 |

When you change any setting, the old dots are removed, because they belong to the old pattern.

## 3. Change the experiment

Every slider and button on the left changes the experiment. The pattern changes at once.

| Setting | Range | What you see |
|---|---|---|
| **Light / Electrons** | | what goes through the slits (see section 5) |
| **Wavelength** | 380 nm to 750 nm | a longer wave gives wider stripes |
| **Slit width** | 0.1 um to 1 mm | narrower slits spread the wave more, so the bright middle area is wider |
| **Distance between slits** | 0.1 um to 5 mm | slits further apart give narrower stripes |
| **Distance to the screen** | 0.1 m to 10 m | a screen further away gives wider stripes |
| **Number of slits** | 1 to 5 | with more slits, the bright stripes get sharper |
| **Detector at the slits** | on or off | see section 4 |
| **Reset** | | goes back to the starting settings |

The size of the screen depends only on the slits. Wider slits, or slits further apart, make
the screen smaller, so that the stripes never get too thin to see. So when you move those two
sliders, also watch the numbers under the band: they show how much smaller or bigger the screen
got. The wavelength and the distance to the screen do not change the size of the screen, so
you can see them make the stripes wider or narrower directly.

## 4. The detector

Tick **Detector at the slits**. Now a detector finds out which slit each particle goes through.

![With the detector on, the fine stripes are gone](images/detector.png)

The fine stripes disappear. Only the wide bright area in the middle is left: the pattern of
each slit on its own. Once the path of every particle is known, the waves from the two slits
can no longer interfere. Untick it, and the stripes come back.

## 5. Electrons

Click **Electrons**. The wavelength slider is replaced by **Voltage** (10 V to 50 000 V), which
speeds up the electrons. Under it, the app shows the wavelength of the electrons:
a higher voltage gives faster electrons and a shorter wave.

![Electrons at 50 000 V make the same stripes, on a much smaller screen](images/electrons.png)

Electrons make the same kind of stripes as light, so they behave like waves too. Look at the
numbers under the band: the screen is now only a few hundred nanometres wide, because the
wave of an electron is about 100 000 times shorter than the wave of light.

At a low voltage the electron wave gets much longer, and one stripe becomes wider than the
whole screen, so you only see one bright area. To see the stripes, use a high voltage, for
example the starting value of 50 000 V.

## 6. Settings that do not make sense

The sliders cannot go past their limits. Some combinations are still impossible, for example
slits that are wider than the distance between them, so they would overlap.

![A red message explains what is wrong](images/error.png)

The app then shows a red message that says what is wrong, and keeps showing the
**last good settings** until the problem is fixed. It never closes or crashes because of a setting.

## 7. The 3D ripple tank

Click **Tank 3D** at the top right.

![Water waves go through the slits and cross behind the wall](images/tank.png)

This view shows the wave itself, as waves on water in a tank. Straight waves come from one
side, hit the grey wall and go through the slits. Behind the wall, the round waves from the
slits cross: where a crest meets a crest the water rises higher, and where a crest meets a
trough it stays calm. Those calm lines are the dark stripes on the screen.

- **Drag** with the mouse on the picture to turn the tank.
- **Scroll** to move closer or further away.
- **Pause** and **Restart** work here too. **Speed** only changes the particles.

The tank is a model, not real size: real slits are hundreds of waves apart, which would need far
too many points to compute. Only the number of slits, their width compared with the distance
between them, and the wavelength of light change the tank. The detector does not.

Click **Screen** to go back. The dots are still there.

## 8. Help inside the app

Click **Help** at any time. A short version of this manual appears over the picture.
Click **Close help** to hide it again.

![The help panel](images/help.png)
