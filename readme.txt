
[구현 방식]
- 기존 Test_DDraw 프로젝트에서는 이미지 객체들을 로딩하고 필요할 때 Invalidate()을 통해 OnPaint()에서 render하는 방식이었으나
  이 프로젝트에서는 render thread를 구동하고 flag에 따라 re render하도록 구현한다.

